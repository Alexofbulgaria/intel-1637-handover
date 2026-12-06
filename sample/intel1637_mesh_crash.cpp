// Intel bug #1637 - standalone mesh-shader crash reproducer (Intel Arc A770, igvk64.dll).
// Loads the byte-exact Mesh SPIR-V module captured from the crashing AnyPS5 run and
// issues vkCmdDrawMeshTasksEXT(1,1,1) repeatedly.
#include <vulkan/vulkan.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static std::vector<std::uint32_t> LoadSpirv(const std::string& path) {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) { std::fprintf(stderr, "cannot open %s\n", path.c_str()); std::exit(2); }
    std::fseek(f, 0, SEEK_END);
    const long bytes = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    std::vector<std::uint32_t> words((bytes + 3) / 4);
    if (std::fread(words.data(), 1, bytes, f) != static_cast<size_t>(bytes)) { std::exit(2); }
    std::fclose(f);
    return words;
}

#define CHECK(expr, what) do { const VkResult _r = (expr); \
    if (_r != VK_SUCCESS) { std::fprintf(stderr, "%s failed: %d\n", what, (int)_r); std::exit(1); } } while (0)

int main(int argc, char** argv) {
    std::fprintf(stderr, "PHASE sample-start\n"); std::fflush(stderr);
    const std::string dir = argc > 1 ? argv[1] : ".";
    const int attempts = argc > 2 ? std::atoi(argv[2]) : 6;
    const bool withFragment = argc > 3 && std::strcmp(argv[3], "meshfrag") == 0;
    const bool validate = std::getenv("VALIDATE") && std::getenv("VALIDATE")[0] == '1';

    // ---- instance ----
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO, nullptr, "intel1637-sample",
                          VK_MAKE_VERSION(1, 0, 0), nullptr, VK_API_VERSION_1_3};
    const char* layers[] = {"VK_LAYER_KHRONOS_validation"};
    VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, nullptr, 0, &app,
                             validate ? 1u : 0u, validate ? layers : nullptr, 0, nullptr};
    VkInstance instance = VK_NULL_HANDLE;
    CHECK(vkCreateInstance(&ici, nullptr, &instance), "vkCreateInstance");
    if (validate) {
        std::uint32_t ln = 0; vkEnumerateInstanceLayerProperties(&ln, nullptr);
        std::vector<VkLayerProperties> ls(ln); vkEnumerateInstanceLayerProperties(&ln, ls.data());
        for (const auto& l : ls)
            if (std::strcmp(l.layerName, "VK_LAYER_KHRONOS_validation") == 0)
                std::fprintf(stderr, "PHASE validation-layer spec %u impl %u\n", l.specVersion, l.implementationVersion);
    }
    std::fflush(stderr);

    // ---- pick Intel discrete GPU ----
    std::uint32_t n = 0; vkEnumeratePhysicalDevices(instance, &n, nullptr);
    if (n == 0) { std::fprintf(stderr, "no device\n"); return 1; }
    std::vector<VkPhysicalDevice> pd(n); vkEnumeratePhysicalDevices(instance, &n, pd.data());
    VkPhysicalDevice physical = pd[0];
    VkPhysicalDeviceProperties props{};
    for (std::uint32_t i = 0; i < n; ++i) {
        vkGetPhysicalDeviceProperties(pd[i], &props);
        if (props.vendorID == 0x8086 && props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) { physical = pd[i]; break; }
    }
    vkGetPhysicalDeviceProperties(physical, &props);
    std::fprintf(stderr, "PHASE device %s vendor 0x%x device 0x%x api 0x%x driver %u\n",
                 props.deviceName, props.vendorID, props.deviceID, props.apiVersion, props.driverVersion);
    std::fflush(stderr);

    std::uint32_t qn = 0; vkGetPhysicalDeviceQueueFamilyProperties(physical, &qn, nullptr);
    std::vector<VkQueueFamilyProperties> qf(qn);
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &qn, qf.data());
    std::uint32_t family = 0;
    for (std::uint32_t i = 0; i < qn; ++i)
        if (qf[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) { family = i; break; }

    // ---- device: mesh shader + subgroup size control + dynamic rendering ----
    const float priority = 1.0f;
    VkDeviceQueueCreateInfo qinfo{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO, nullptr, 0, family, 1, &priority};
    const char* exts[] = {VK_EXT_MESH_SHADER_EXTENSION_NAME, VK_EXT_SUBGROUP_SIZE_CONTROL_EXTENSION_NAME};
    VkPhysicalDeviceMeshShaderFeaturesEXT mesh{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_FEATURES_EXT};
    mesh.meshShader = VK_TRUE; mesh.taskShader = VK_FALSE;
    VkPhysicalDeviceVulkan12Features v12{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES, &mesh};

    VkPhysicalDeviceVulkan13Features v13{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES, &v12};
    v13.subgroupSizeControl = VK_TRUE; v13.dynamicRendering = VK_TRUE; v13.synchronization2 = VK_TRUE;
    VkDeviceCreateInfo dci{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO, &v13, 0, 1, &qinfo, 0, nullptr, 2, exts};
    VkDevice device = VK_NULL_HANDLE;
    CHECK(vkCreateDevice(physical, &dci, nullptr, &device), "vkCreateDevice");
    VkQueue queue = VK_NULL_HANDLE; vkGetDeviceQueue(device, family, 0, &queue);
    // vkCmdDrawMeshTasksEXT is an extension entry point: query the device
    // dispatch directly (the instance-level trampoline can jump through a
    // NULL dispatch slot for extension commands).
    const auto pfnDrawMesh = reinterpret_cast<PFN_vkCmdDrawMeshTasksEXT>(
        vkGetDeviceProcAddr(device, "vkCmdDrawMeshTasksEXT"));
    if (pfnDrawMesh == nullptr) { std::fprintf(stderr, "vkCmdDrawMeshTasksEXT not found\n"); return 1; }
    std::fprintf(stderr, "PHASE mesh-entry %p\n", reinterpret_cast<void*>(pfnDrawMesh));
    const auto pfnBeginPass = reinterpret_cast<PFN_vkCmdBeginRenderPass>(vkGetDeviceProcAddr(device, "vkCmdBeginRenderPass"));
    const auto pfnEndPass   = reinterpret_cast<PFN_vkCmdEndRenderPass>(vkGetDeviceProcAddr(device, "vkCmdEndRenderPass"));
    const auto pfnBindPipeline   = reinterpret_cast<PFN_vkCmdBindPipeline>(vkGetDeviceProcAddr(device, "vkCmdBindPipeline"));
    if (pfnDrawMesh == nullptr || pfnBindPipeline == nullptr || pfnBeginPass == nullptr || pfnEndPass == nullptr) {
        std::fprintf(stderr, "device entry point NULL (draw=%p bind=%p beginPass=%p endPass=%p) - aborting\n",
                     reinterpret_cast<void*>(pfnDrawMesh), reinterpret_cast<void*>(pfnBindPipeline),
                     reinterpret_cast<void*>(pfnBeginPass), reinterpret_cast<void*>(pfnEndPass));
        std::fflush(stderr);
        return 1;
    }
    std::fprintf(stderr, "PHASE entries: begin=%p end=%p bind=%p mesh=%p\n",
                 reinterpret_cast<void*>(pfnBeginPass), reinterpret_cast<void*>(pfnEndPass),
                 reinterpret_cast<void*>(pfnBindPipeline), reinterpret_cast<void*>(pfnDrawMesh));
    std::fflush(stderr);
    std::fprintf(stderr, "PHASE device-ready\n"); std::fflush(stderr);

    // ---- shader modules (byte-exact capture) ----
    const std::vector<std::uint32_t> meshWords = LoadSpirv(dir + "/spirv-007-stage7.bin");
    VkShaderModuleCreateInfo mci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO, nullptr, 0,
                                 meshWords.size() * 4, meshWords.data()};
    VkShaderModule meshModule = VK_NULL_HANDLE;
    CHECK(vkCreateShaderModule(device, &mci, nullptr, &meshModule), "mesh vkCreateShaderModule");
    std::fprintf(stderr, "PHASE mesh-module bytes %zu\n", meshWords.size() * 4); std::fflush(stderr);
    VkShaderModule fragModule = VK_NULL_HANDLE;
    if (withFragment) {
        const auto fw = LoadSpirv(dir + "/spirv-008-stage5.bin");
        VkShaderModuleCreateInfo fci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO, nullptr, 0,
                                     fw.size() * 4, fw.data()};
        CHECK(vkCreateShaderModule(device, &fci, nullptr, &fragModule), "frag vkCreateShaderModule");
    }

    // ---- pipeline layout: push constants only (mesh uses no descriptor sets) ----
    const VkShaderStageFlags pcStages = VK_SHADER_STAGE_MESH_BIT_EXT |
                                        (withFragment ? VK_SHADER_STAGE_FRAGMENT_BIT : 0);
    const VkPushConstantRange range{pcStages, 0, 128};
    VkPipelineLayoutCreateInfo lci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO, nullptr, 0,
                                  0, nullptr, 1, &range};
    VkPipelineLayout layout = VK_NULL_HANDLE;
    CHECK(vkCreatePipelineLayout(device, &lci, nullptr, &layout), "vkCreatePipelineLayout");

    // ---- stages (mesh subgroup size 32, as in the crashing pipeline) ----
    VkPipelineShaderStageRequiredSubgroupSizeCreateInfoEXT rss{
        VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_REQUIRED_SUBGROUP_SIZE_CREATE_INFO_EXT, nullptr, 32};
    VkPipelineShaderStageCreateInfo stages[2]{};
    stages[0] = VkPipelineShaderStageCreateInfo{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, &rss, 0,
                 VK_SHADER_STAGE_MESH_BIT_EXT, meshModule, "main"};
    std::uint32_t stageCount = 1;
    if (withFragment) {
        stages[1] = VkPipelineShaderStageCreateInfo{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, nullptr, 0,
                     VK_SHADER_STAGE_FRAGMENT_BIT, fragModule, "main"};
        stageCount = 2;
    }

    // Classic no-attachment render pass (rasterizer discard; core 1.0 path)
    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    VkRenderPassCreateInfo rpi{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO, nullptr, 0,
                                0, nullptr, 1, &subpass, 0, nullptr};
    VkRenderPass renderPass = VK_NULL_HANDLE;
    CHECK(vkCreateRenderPass(device, &rpi, nullptr, &renderPass), "vkCreateRenderPass");
    VkFramebufferCreateInfo fbi{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO, nullptr, 0,
                                renderPass, 0, nullptr, 8, 8, 1};
    VkFramebuffer framebuffer = VK_NULL_HANDLE;
    CHECK(vkCreateFramebuffer(device, &fbi, nullptr, &framebuffer), "vkCreateFramebuffer");
    // ---- fixed state: rasterizerDiscardEnable=TRUE, as observed (discard=1) ----
    VkPipelineRasterizationStateCreateInfo raster{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    raster.rasterizerDiscardEnable = VK_TRUE;
    raster.polygonMode = VK_POLYGON_MODE_FILL;
    raster.cullMode = VK_CULL_MODE_NONE;
    raster.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    raster.lineWidth = 1.0f;
    const VkViewport vp{0.0f, 0.0f, 8.0f, 8.0f, 0.0f, 1.0f};
    const VkRect2D sc{{0, 0}, {8, 8}};
    VkPipelineViewportStateCreateInfo viewport{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    viewport.viewportCount = 1; viewport.scissorCount = 1;
    viewport.pViewports = &vp; viewport.pScissors = &sc;
    VkPipelineMultisampleStateCreateInfo msaa{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    msaa.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo depth{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    VkPipelineColorBlendStateCreateInfo blend{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    blend.attachmentCount = 0;

    // ---- dynamic rendering with no attachments ----
    VkPipelineRenderingCreateInfo rendering{VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    rendering.colorAttachmentCount = 0;

    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO, nullptr};
    pi.stageCount = stageCount;          pi.pStages = stages;
    pi.pVertexInputState = nullptr;      pi.pInputAssemblyState = nullptr; // allowed with mesh stage
    pi.pViewportState = &viewport;      pi.pRasterizationState = &raster;
    pi.pMultisampleState = &msaa;       pi.pDepthStencilState = &depth;
    pi.pColorBlendState = &blend;       pi.pDynamicState = nullptr;
    pi.layout = layout;                 pi.renderPass = renderPass; pi.subpass = 0;
    VkPipeline pipeline = VK_NULL_HANDLE;
    CHECK(vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pi, nullptr, &pipeline),
          "vkCreateGraphicsPipelines");
    std::fprintf(stderr, "PHASE pipeline-created stages %u fragment %d discard 1 subgroup 32\n",
                 stageCount, withFragment ? 1 : 0);
    std::fflush(stderr);

    // ---- command buffer: one mesh draw + submit, repeated ----
    VkCommandPoolCreateInfo cpi{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, nullptr, family,
                                VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT};
    VkCommandPool pool = VK_NULL_HANDLE;
    CHECK(vkCreateCommandPool(device, &cpi, nullptr, &pool), "vkCreateCommandPool");
    VkCommandBufferAllocateInfo cai{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, nullptr,
                                    pool, VK_COMMAND_BUFFER_LEVEL_PRIMARY, 1};
    VkCommandBuffer cmd = VK_NULL_HANDLE;
    CHECK(vkAllocateCommandBuffers(device, &cai, &cmd), "vkAllocateCommandBuffers");
    VkFenceCreateInfo fenceInfo{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    VkFence fence = VK_NULL_HANDLE;
    CHECK(vkCreateFence(device, &fenceInfo, nullptr, &fence), "vkCreateFence");

    std::uint8_t pc[128] = {}; // zeroed push-constant block (matches driver's assembled block default state)

    for (int i = 1; i <= attempts; ++i) {
        CHECK(vkResetFences(device, 1, &fence), "vkResetFences");
        CHECK(vkResetCommandBuffer(cmd, 0), "vkResetCommandBuffer");
        VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
        CHECK(vkBeginCommandBuffer(cmd, &bi), "vkBeginCommandBuffer");
        VkRenderPassBeginInfo rbi{VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO, nullptr,
                                  renderPass, framebuffer, VkRect2D{{0, 0}, {8, 8}}, 0, nullptr};
        std::fprintf(stderr, "PHASE before vkCmdBeginRenderPass\n"); std::fflush(stderr);
        pfnBeginPass(cmd, &rbi, VK_SUBPASS_CONTENTS_INLINE);
        std::fprintf(stderr, "PHASE before vkCmdBindPipeline\n"); std::fflush(stderr);
        pfnBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
        std::fprintf(stderr, "PHASE before vkCmdPushConstants\n"); std::fflush(stderr);
        vkCmdPushConstants(cmd, layout, pcStages, 0, sizeof(pc), pc);
        std::fprintf(stderr, "PHASE before vkCmdDrawMeshTasksEXT\n"); std::fflush(stderr);
        pfnDrawMesh(cmd, 1, 1, 1);   // <-- the crashing call in the archived run
        std::fprintf(stderr, "PHASE before vkCmdEndRenderPass\n"); std::fflush(stderr);
        pfnEndPass(cmd);
        std::fprintf(stderr, "PHASE before vkEndCommandBuffer\n"); std::fflush(stderr);
        CHECK(vkEndCommandBuffer(cmd), "vkEndCommandBuffer");
        VkSubmitInfo si{VK_STRUCTURE_TYPE_SUBMIT_INFO};
        si.commandBufferCount = 1; si.pCommandBuffers = &cmd;
        std::fprintf(stderr, "PHASE before vkQueueSubmit\n"); std::fflush(stderr);
        CHECK(vkQueueSubmit(queue, 1, &si, fence), "vkQueueSubmit");
        CHECK(vkWaitForFences(device, 1, &fence, VK_TRUE, UINT64_MAX), "vkWaitForFences");
        std::fprintf(stderr, "PHASE attempt %d/%d completed\n", i, attempts);
        std::fflush(stderr);
    }

    std::fprintf(stderr, "PHASE sample-finished-no-crash attempts %d\n", attempts);
    vkDestroyFence(device, fence, nullptr);
    vkDestroyCommandPool(device, pool, nullptr);
    vkDestroyPipeline(device, pipeline, nullptr);
    vkDestroyPipelineLayout(device, layout, nullptr);
    vkDestroyShaderModule(device, meshModule, nullptr);
    if (withFragment) vkDestroyShaderModule(device, fragModule, nullptr);
    vkDestroyDevice(device, nullptr);
    vkDestroyInstance(instance, nullptr);
    return 0;
}
