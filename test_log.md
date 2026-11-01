PS D:\projects\game\bin> ."D:/projects/game/bin/gpu_test.exe"
[==========] Running 23 tests from 9 test suites.
[----------] Global test environment set-up.
[----------] 4 tests from LogicFixture
[ RUN      ] LogicFixture.MappedBufferAcceptsDataWithinCapacity
[TRACE] instance.cpp                  | create                        [20  ]: Start vulkan instance initialization
Validation Warning: [ VALIDATION-SETTINGS ] | MessageID = 0x7f1922d7
vkCreateInstance(): Both GPU Assisted Validation and Normal Core Check Validation are enabled, this is not recommend as it  will be very slow. Once all errors in Core Check are solved, please disable, then only use GPU-AV for best performance.

Validation Warning: [ BestPractices-specialuse-extension ] | MessageID = 0x675dc32e
vkCreateInstance(): Attempting to enable extension VK_EXT_debug_utils, but this extension is intended to support use by applications when debugging and it is strongly recommended that it be otherwise avoided.

[TRACE] instance.cpp                  | create                        [20  ]:   End vulkan instance initialization
[TRACE] debug_callback.cpp            | subscribe                     [88  ]: Start Subscribe to debug message callback function
[TRACE] debug_callback.cpp            | subscribe                     [88  ]:   End Subscribe to debug message callback function
[TRACE] device.cpp                    | create                        [30  ]: Start logical device initialization
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Attempting to enable deprecated extension VK_KHR_shader_draw_parameters, but this extension has been promoted to 1.1.0 (0x00401000).
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing fragmentStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing vertexPipelineStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing shaderInt64 to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceTimelineSemaphoreFeatures to pNext with timelineSemaphore set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceVulkanMemoryModelFeatures to pNext with vulkanMemoryModel and vulkanMemoryModelDeviceScope set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceBufferDeviceAddressFeatures to pNext with bufferDeviceAddress set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceScalarBlockLayoutFeatures to pNext with scalarBlockLayout set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDevice8BitStorageFeatures to pNext with storageBuffer8BitAccess set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Ray Query validation option was enabled, but the rayQuery feature was not supported [Disabling gpuav_validate_ray_query]
[TRACE] device.cpp                    | create                        [30  ]:   End logical device initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]: Start get queue initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]:   End get queue initialization
[TRACE] queue.cpp                     | Queue                         [13  ]: Start queue fences & semaphores initialization
[TRACE] queue.cpp                     | Queue                         [13  ]:   End queue fences & semaphores initialization
[TRACE] command_pool.cpp              | create                        [24  ]: Start command pool initialization
[TRACE] command_pool.cpp              | create                        [24  ]:   End command pool initialization
[TRACE] base_buffer.cpp               | BaseBuffer                    [14  ]: Start base buffer (memory allocation) creation
[TRACE] base_buffer.cpp               | BaseBuffer                    [14  ]:   End base buffer (memory allocation) creation
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan performance log: vkBindBufferMemory(): Trying to bind VkBuffer 0x1c000000001c to a memory block which is fully consumed by 
the buffer. The required size of the allocation is 256, but smaller buffers like this should be sub-allocated from larger memory blocks. (Current threshold is 1048576 bytes)
[       OK ] LogicFixture.MappedBufferAcceptsDataWithinCapacity (75 ms)
[ RUN      ] LogicFixture.StagingBufferUploadsPixelsIntoImage
[TRACE] instance.cpp                  | create                        [20  ]: Start vulkan instance initialization
Validation Warning: [ VALIDATION-SETTINGS ] | MessageID = 0x7f1922d7
vkCreateInstance(): Both GPU Assisted Validation and Normal Core Check Validation are enabled, this is not recommend as it  will be very slow. Once all errors in Core Check are solved, please disable, then only use GPU-AV for best performance.

Validation Warning: [ BestPractices-specialuse-extension ] | MessageID = 0x675dc32e
vkCreateInstance(): Attempting to enable extension VK_EXT_debug_utils, but this extension is intended to support use by applications when debugging and it is strongly recommended that it be otherwise avoided.
[TRACE] instance.cpp                  | create                        [20  ]:   End vulkan instance initialization
[TRACE] debug_callback.cpp            | subscribe                     [88  ]: Start Subscribe to debug message callback function
[TRACE] debug_callback.cpp            | subscribe                     [88  ]:   End Subscribe to debug message callback function
[TRACE] device.cpp                    | create                        [30  ]: Start logical device initialization
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Attempting to enable deprecated extension VK_KHR_shader_draw_parameters, but this extension has been promoted to 1.1.0 (0x00401000).
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing fragmentStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing vertexPipelineStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing shaderInt64 to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceTimelineSemaphoreFeatures to pNext with timelineSemaphore set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceVulkanMemoryModelFeatures to pNext with vulkanMemoryModel and vulkanMemoryModelDeviceScope set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceBufferDeviceAddressFeatures to pNext with bufferDeviceAddress set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceScalarBlockLayoutFeatures to pNext with scalarBlockLayout set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDevice8BitStorageFeatures to pNext with storageBuffer8BitAccess set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Ray Query validation option was enabled, but the rayQuery feature was not supported [Disabling gpuav_validate_ray_query]
[TRACE] device.cpp                    | create                        [30  ]:   End logical device initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]: Start get queue initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]:   End get queue initialization
[TRACE] queue.cpp                     | Queue                         [13  ]: Start queue fences & semaphores initialization
[TRACE] queue.cpp                     | Queue                         [13  ]:   End queue fences & semaphores initialization
[TRACE] command_pool.cpp              | create                        [24  ]: Start command pool initialization
[TRACE] command_pool.cpp              | create                        [24  ]:   End command pool initialization
[TRACE] base_buffer.cpp               | BaseBuffer                    [14  ]: Start base buffer (memory allocation) creation
[TRACE] base_buffer.cpp               | BaseBuffer                    [14  ]:   End base buffer (memory allocation) creation
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan performance log: vkBindImageMemory(): Trying to bind VkImage 0x390000000039 to a memory block which is fully consumed by the image. The required size of the allocation is 256, but smaller images like this should be sub-allocated from larger memory blocks. (Current threshold is 1048576 bytes)
[TRACE] staging_buffer.cpp            | StagingBuffer                 [9   ]: Start staging buffer creation
[TRACE] base_buffer.cpp               | BaseBuffer                    [14  ]: Start base buffer (memory allocation) creation
[TRACE] base_buffer.cpp               | BaseBuffer                    [14  ]:   End base buffer (memory allocation) creation
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan performance log: vkBindBufferMemory(): Trying to bind VkBuffer 0x3b000000003b to a memory block which is fully consumed by 
the buffer. The required size of the allocation is 384, but smaller buffers like this should be sub-allocated from larger memory blocks. (Current threshold is 1048576 bytes)
[TRACE] staging_buffer.cpp            | StagingBuffer                 [9   ]:   End staging buffer creation
[       OK ] LogicFixture.StagingBufferUploadsPixelsIntoImage (57 ms)
[ RUN      ] LogicFixture.LogicDeviceDelegatesMemoryTypeSelection
[TRACE] instance.cpp                  | create                        [20  ]: Start vulkan instance initialization
Validation Warning: [ VALIDATION-SETTINGS ] | MessageID = 0x7f1922d7
vkCreateInstance(): Both GPU Assisted Validation and Normal Core Check Validation are enabled, this is not recommend as it  will be very slow. Once all errors in Core Check are solved, please disable, then only use GPU-AV for best performance.

Validation Warning: [ BestPractices-specialuse-extension ] | MessageID = 0x675dc32e
vkCreateInstance(): Attempting to enable extension VK_EXT_debug_utils, but this extension is intended to support use by applications when debugging and it is strongly recommended that it be otherwise avoided.
[TRACE] instance.cpp                  | create                        [20  ]:   End vulkan instance initialization
[TRACE] debug_callback.cpp            | subscribe                     [88  ]: Start Subscribe to debug message callback function
[TRACE] debug_callback.cpp            | subscribe                     [88  ]:   End Subscribe to debug message callback function
[TRACE] device.cpp                    | create                        [30  ]: Start logical device initialization
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Attempting to enable deprecated extension VK_KHR_shader_draw_parameters, but this extension has been promoted to 1.1.0 (0x00401000).
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing fragmentStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing vertexPipelineStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing shaderInt64 to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceTimelineSemaphoreFeatures to pNext with timelineSemaphore set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceVulkanMemoryModelFeatures to pNext with vulkanMemoryModel and vulkanMemoryModelDeviceScope set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceBufferDeviceAddressFeatures to pNext with bufferDeviceAddress set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceScalarBlockLayoutFeatures to pNext with scalarBlockLayout set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDevice8BitStorageFeatures to pNext with storageBuffer8BitAccess set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Ray Query validation option was enabled, but the rayQuery feature was not supported [Disabling gpuav_validate_ray_query]
[TRACE] device.cpp                    | create                        [30  ]:   End logical device initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]: Start get queue initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]:   End get queue initialization
[TRACE] queue.cpp                     | Queue                         [13  ]: Start queue fences & semaphores initialization
[TRACE] queue.cpp                     | Queue                         [13  ]:   End queue fences & semaphores initialization
[TRACE] command_pool.cpp              | create                        [24  ]: Start command pool initialization
[TRACE] command_pool.cpp              | create                        [24  ]:   End command pool initialization
[       OK ] LogicFixture.LogicDeviceDelegatesMemoryTypeSelection (47 ms)
[ RUN      ] LogicFixture.CreatesRenderPassForColorFormat
[TRACE] instance.cpp                  | create                        [20  ]: Start vulkan instance initialization
Validation Warning: [ VALIDATION-SETTINGS ] | MessageID = 0x7f1922d7
vkCreateInstance(): Both GPU Assisted Validation and Normal Core Check Validation are enabled, this is not recommend as it  will be very slow. Once all errors in Core Check are solved, please disable, then only use GPU-AV for best performance.

Validation Warning: [ BestPractices-specialuse-extension ] | MessageID = 0x675dc32e
vkCreateInstance(): Attempting to enable extension VK_EXT_debug_utils, but this extension is intended to support use by applications when debugging and it is strongly recommended that it be otherwise avoided.
[TRACE] instance.cpp                  | create                        [20  ]:   End vulkan instance initialization
[TRACE] debug_callback.cpp            | subscribe                     [88  ]: Start Subscribe to debug message callback function
[TRACE] debug_callback.cpp            | subscribe                     [88  ]:   End Subscribe to debug message callback function
[TRACE] device.cpp                    | create                        [30  ]: Start logical device initialization
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Attempting to enable deprecated extension VK_KHR_shader_draw_parameters, but this extension has been promoted to 1.1.0 (0x00401000).
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing fragmentStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing vertexPipelineStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing shaderInt64 to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceTimelineSemaphoreFeatures to pNext with timelineSemaphore set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceVulkanMemoryModelFeatures to pNext with vulkanMemoryModel and vulkanMemoryModelDeviceScope set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceBufferDeviceAddressFeatures to pNext with bufferDeviceAddress set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceScalarBlockLayoutFeatures to pNext with scalarBlockLayout set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDevice8BitStorageFeatures to pNext with storageBuffer8BitAccess set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Ray Query validation option was enabled, but the rayQuery feature was not supported [Disabling gpuav_validate_ray_query]
[TRACE] device.cpp                    | create                        [30  ]:   End logical device initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]: Start get queue initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]:   End get queue initialization
[TRACE] queue.cpp                     | Queue                         [13  ]: Start queue fences & semaphores initialization
[TRACE] queue.cpp                     | Queue                         [13  ]:   End queue fences & semaphores initialization
[TRACE] command_pool.cpp              | create                        [24  ]: Start command pool initialization
[TRACE] command_pool.cpp              | create                        [24  ]:   End command pool initialization
[TRACE] render_pass.cpp               | create                        [18  ]: Start render pass initialization
[TRACE] render_pass.cpp               | create                        [18  ]:   End render pass initialization
[TRACE] render_pass.cpp               | operator ()                   [38  ]: Start render pass termination
[TRACE] render_pass.cpp               | operator ()                   [38  ]:   End render pass termination
[       OK ] LogicFixture.CreatesRenderPassForColorFormat (46 ms)
[----------] 4 tests from LogicFixture (229 ms total)

[----------] 5 tests from CommandTest
[ RUN      ] CommandTest.AllocatesCommandBufferAndRecordsEmptyCommand
[TRACE] instance.cpp                  | create                        [20  ]: Start vulkan instance initialization
Validation Warning: [ VALIDATION-SETTINGS ] | MessageID = 0x7f1922d7
vkCreateInstance(): Both GPU Assisted Validation and Normal Core Check Validation are enabled, this is not recommend as it  will be very slow. Once all errors in Core Check are solved, please disable, then only use GPU-AV for best performance.

Validation Warning: [ BestPractices-specialuse-extension ] | MessageID = 0x675dc32e
vkCreateInstance(): Attempting to enable extension VK_EXT_debug_utils, but this extension is intended to support use by applications when debugging and it is strongly recommended that it be otherwise avoided.
[TRACE] instance.cpp                  | create                        [20  ]:   End vulkan instance initialization
[TRACE] debug_callback.cpp            | subscribe                     [88  ]: Start Subscribe to debug message callback function
[TRACE] debug_callback.cpp            | subscribe                     [88  ]:   End Subscribe to debug message callback function
[TRACE] device.cpp                    | create                        [30  ]: Start logical device initialization
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Attempting to enable deprecated extension VK_KHR_shader_draw_parameters, but this extension has been promoted to 1.1.0 (0x00401000).
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing fragmentStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing vertexPipelineStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing shaderInt64 to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceTimelineSemaphoreFeatures to pNext with timelineSemaphore set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceVulkanMemoryModelFeatures to pNext with vulkanMemoryModel and vulkanMemoryModelDeviceScope set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceBufferDeviceAddressFeatures to pNext with bufferDeviceAddress set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceScalarBlockLayoutFeatures to pNext with scalarBlockLayout set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDevice8BitStorageFeatures to pNext with storageBuffer8BitAccess set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Ray Query validation option was enabled, but the rayQuery feature was not supported [Disabling gpuav_validate_ray_query]
[TRACE] device.cpp                    | create                        [30  ]:   End logical device initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]: Start get queue initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]:   End get queue initialization
[TRACE] queue.cpp                     | Queue                         [13  ]: Start queue fences & semaphores initialization
[TRACE] queue.cpp                     | Queue                         [13  ]:   End queue fences & semaphores initialization
[TRACE] command_pool.cpp              | create                        [24  ]: Start command pool initialization
[TRACE] command_pool.cpp              | create                        [24  ]:   End command pool initialization
[       OK ] CommandTest.AllocatesCommandBufferAndRecordsEmptyCommand (49 ms)
[ RUN      ] CommandTest.BeginTwiceThrows
[TRACE] instance.cpp                  | create                        [20  ]: Start vulkan instance initialization
Validation Warning: [ VALIDATION-SETTINGS ] | MessageID = 0x7f1922d7
vkCreateInstance(): Both GPU Assisted Validation and Normal Core Check Validation are enabled, this is not recommend as it  will be very slow. Once all errors in Core Check are solved, please disable, then only use GPU-AV for best performance.

Validation Warning: [ BestPractices-specialuse-extension ] | MessageID = 0x675dc32e
vkCreateInstance(): Attempting to enable extension VK_EXT_debug_utils, but this extension is intended to support use by applications when debugging and it is strongly recommended that it be otherwise avoided.
[TRACE] instance.cpp                  | create                        [20  ]:   End vulkan instance initialization
[TRACE] debug_callback.cpp            | subscribe                     [88  ]: Start Subscribe to debug message callback function
[TRACE] debug_callback.cpp            | subscribe                     [88  ]:   End Subscribe to debug message callback function
[TRACE] device.cpp                    | create                        [30  ]: Start logical device initialization
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Attempting to enable deprecated extension VK_KHR_shader_draw_parameters, but this extension has been promoted to 1.1.0 (0x00401000).
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing fragmentStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing vertexPipelineStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing shaderInt64 to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceTimelineSemaphoreFeatures to pNext with timelineSemaphore set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceVulkanMemoryModelFeatures to pNext with vulkanMemoryModel and vulkanMemoryModelDeviceScope set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceBufferDeviceAddressFeatures to pNext with bufferDeviceAddress set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceScalarBlockLayoutFeatures to pNext with scalarBlockLayout set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDevice8BitStorageFeatures to pNext with storageBuffer8BitAccess set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Ray Query validation option was enabled, but the rayQuery feature was not supported [Disabling gpuav_validate_ray_query]
[TRACE] device.cpp                    | create                        [30  ]:   End logical device initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]: Start get queue initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]:   End get queue initialization
[TRACE] queue.cpp                     | Queue                         [13  ]: Start queue fences & semaphores initialization
[TRACE] queue.cpp                     | Queue                         [13  ]:   End queue fences & semaphores initialization
[TRACE] command_pool.cpp              | create                        [24  ]: Start command pool initialization
[TRACE] command_pool.cpp              | create                        [24  ]:   End command pool initialization
[EXEPT] base_command.cpp              | end                           [97  ]: Command has been already ended
[EXEPT] base_command.cpp              | begin                         [83  ]: Command has been already began
[EXEPT] base_command.cpp              | end                           [97  ]: Command has been already ended
[       OK ] CommandTest.BeginTwiceThrows (59 ms)
[ RUN      ] CommandTest.AllocatesDrawCommandBuffersWithIndexes
[TRACE] instance.cpp                  | create                        [20  ]: Start vulkan instance initialization
Validation Warning: [ VALIDATION-SETTINGS ] | MessageID = 0x7f1922d7
vkCreateInstance(): Both GPU Assisted Validation and Normal Core Check Validation are enabled, this is not recommend as it  will be very slow. Once all errors in Core Check are solved, please disable, then only use GPU-AV for best performance.

Validation Warning: [ BestPractices-specialuse-extension ] | MessageID = 0x675dc32e
vkCreateInstance(): Attempting to enable extension VK_EXT_debug_utils, but this extension is intended to support use by applications when debugging and it is strongly recommended that it be otherwise avoided.
[TRACE] instance.cpp                  | create                        [20  ]:   End vulkan instance initialization
[TRACE] debug_callback.cpp            | subscribe                     [88  ]: Start Subscribe to debug message callback function
[TRACE] debug_callback.cpp            | subscribe                     [88  ]:   End Subscribe to debug message callback function
[TRACE] device.cpp                    | create                        [30  ]: Start logical device initialization
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Attempting to enable deprecated extension VK_KHR_shader_draw_parameters, but this extension has been promoted to 1.1.0 (0x00401000).
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing fragmentStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing vertexPipelineStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing shaderInt64 to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceTimelineSemaphoreFeatures to pNext with timelineSemaphore set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceVulkanMemoryModelFeatures to pNext with vulkanMemoryModel and vulkanMemoryModelDeviceScope set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceBufferDeviceAddressFeatures to pNext with bufferDeviceAddress set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceScalarBlockLayoutFeatures to pNext with scalarBlockLayout set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDevice8BitStorageFeatures to pNext with storageBuffer8BitAccess set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Ray Query validation option was enabled, but the rayQuery feature was not supported [Disabling gpuav_validate_ray_query]
[TRACE] device.cpp                    | create                        [30  ]:   End logical device initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]: Start get queue initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]:   End get queue initialization
[TRACE] queue.cpp                     | Queue                         [13  ]: Start queue fences & semaphores initialization
[TRACE] queue.cpp                     | Queue                         [13  ]:   End queue fences & semaphores initialization
[TRACE] command_pool.cpp              | create                        [24  ]: Start command pool initialization
[TRACE] command_pool.cpp              | create                        [24  ]:   End command pool initialization
[       OK ] CommandTest.AllocatesDrawCommandBuffersWithIndexes (49 ms)
[ RUN      ] CommandTest.SubmitsOneTimeCommandSynchronously
[TRACE] instance.cpp                  | create                        [20  ]: Start vulkan instance initialization
Validation Warning: [ VALIDATION-SETTINGS ] | MessageID = 0x7f1922d7
vkCreateInstance(): Both GPU Assisted Validation and Normal Core Check Validation are enabled, this is not recommend as it  will be very slow. Once all errors in Core Check are solved, please disable, then only use GPU-AV for best performance.

Validation Warning: [ BestPractices-specialuse-extension ] | MessageID = 0x675dc32e
vkCreateInstance(): Attempting to enable extension VK_EXT_debug_utils, but this extension is intended to support use by applications when debugging and it is strongly recommended that it be otherwise avoided.
[TRACE] instance.cpp                  | create                        [20  ]:   End vulkan instance initialization
[TRACE] debug_callback.cpp            | subscribe                     [88  ]: Start Subscribe to debug message callback function
[TRACE] debug_callback.cpp            | subscribe                     [88  ]:   End Subscribe to debug message callback function
[TRACE] device.cpp                    | create                        [30  ]: Start logical device initialization
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Attempting to enable deprecated extension VK_KHR_shader_draw_parameters, but this extension has been promoted to 1.1.0 (0x00401000).
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing fragmentStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing vertexPipelineStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing shaderInt64 to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceTimelineSemaphoreFeatures to pNext with timelineSemaphore set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceVulkanMemoryModelFeatures to pNext with vulkanMemoryModel and vulkanMemoryModelDeviceScope set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceBufferDeviceAddressFeatures to pNext with bufferDeviceAddress set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceScalarBlockLayoutFeatures to pNext with scalarBlockLayout set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDevice8BitStorageFeatures to pNext with storageBuffer8BitAccess set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Ray Query validation option was enabled, but the rayQuery feature was not supported [Disabling gpuav_validate_ray_query]
[TRACE] device.cpp                    | create                        [30  ]:   End logical device initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]: Start get queue initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]:   End get queue initialization
[TRACE] queue.cpp                     | Queue                         [13  ]: Start queue fences & semaphores initialization
[TRACE] queue.cpp                     | Queue                         [13  ]:   End queue fences & semaphores initialization
[TRACE] command_pool.cpp              | create                        [24  ]: Start command pool initialization
[TRACE] command_pool.cpp              | create                        [24  ]:   End command pool initialization
[       OK ] CommandTest.SubmitsOneTimeCommandSynchronously (54 ms)
[ RUN      ] CommandTest.RecordsImageLayoutBarriers
[TRACE] instance.cpp                  | create                        [20  ]: Start vulkan instance initialization
Validation Warning: [ VALIDATION-SETTINGS ] | MessageID = 0x7f1922d7
vkCreateInstance(): Both GPU Assisted Validation and Normal Core Check Validation are enabled, this is not recommend as it  will be very slow. Once all errors in Core Check are solved, please disable, then only use GPU-AV for best performance.

Validation Warning: [ BestPractices-specialuse-extension ] | MessageID = 0x675dc32e
vkCreateInstance(): Attempting to enable extension VK_EXT_debug_utils, but this extension is intended to support use by applications when debugging and it is strongly recommended that it be otherwise avoided.
[TRACE] instance.cpp                  | create                        [20  ]:   End vulkan instance initialization
[TRACE] debug_callback.cpp            | subscribe                     [88  ]: Start Subscribe to debug message callback function
[TRACE] debug_callback.cpp            | subscribe                     [88  ]:   End Subscribe to debug message callback function
[TRACE] device.cpp                    | create                        [30  ]: Start logical device initialization
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Attempting to enable deprecated extension VK_KHR_shader_draw_parameters, but this extension has been promoted to 1.1.0 (0x00401000).
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing fragmentStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing vertexPipelineStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing shaderInt64 to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceTimelineSemaphoreFeatures to pNext with timelineSemaphore set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceVulkanMemoryModelFeatures to pNext with vulkanMemoryModel and vulkanMemoryModelDeviceScope set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceBufferDeviceAddressFeatures to pNext with bufferDeviceAddress set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceScalarBlockLayoutFeatures to pNext with scalarBlockLayout set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDevice8BitStorageFeatures to pNext with storageBuffer8BitAccess set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Ray Query validation option was enabled, but the rayQuery feature was not supported [Disabling gpuav_validate_ray_query]
[TRACE] device.cpp                    | create                        [30  ]:   End logical device initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]: Start get queue initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]:   End get queue initialization
[TRACE] queue.cpp                     | Queue                         [13  ]: Start queue fences & semaphores initialization
[TRACE] queue.cpp                     | Queue                         [13  ]:   End queue fences & semaphores initialization
[TRACE] command_pool.cpp              | create                        [24  ]: Start command pool initialization
[TRACE] command_pool.cpp              | create                        [24  ]:   End command pool initialization
[TRACE] base_buffer.cpp               | BaseBuffer                    [14  ]: Start base buffer (memory allocation) creation
[TRACE] base_buffer.cpp               | BaseBuffer                    [14  ]:   End base buffer (memory allocation) creation
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan performance log: vkBindImageMemory(): Trying to bind VkImage 0x5190000000519 to a memory block which is fully consumed by the image. The required size of the allocation is 256, but smaller images like this should be sub-allocated from larger memory blocks. (Current threshold is 1048576 bytes)
[       OK ] CommandTest.RecordsImageLayoutBarriers (48 ms)
[----------] 5 tests from CommandTest (263 ms total)

[----------] 1 test from DDSTest
[ RUN      ] DDSTest.ParsesDimensionsAndPixelPointer
[       OK ] DDSTest.ParsesDimensionsAndPixelPointer (0 ms)
[----------] 1 test from DDSTest (0 ms total)

[----------] 3 tests from EventTest
[ RUN      ] EventTest.MousePositionSetsTypeAndPayload
[       OK ] EventTest.MousePositionSetsTypeAndPayload (0 ms)
[ RUN      ] EventTest.MouseInputSetsTypeAndPayload
[       OK ] EventTest.MouseInputSetsTypeAndPayload (0 ms)
[ RUN      ] EventTest.KeyInputSetsTypeAndPayload
[       OK ] EventTest.KeyInputSetsTypeAndPayload (0 ms)
[----------] 3 tests from EventTest (0 ms total)

[----------] 1 test from FontTest
[ RUN      ] FontTest.WritesOneTaskPerCharacter
[EXEPT] font.cpp                      | writeText                     [26  ]: No such character 67
[       OK ] FontTest.WritesOneTaskPerCharacter (0 ms)
[----------] 1 test from FontTest (0 ms total)

[----------] 1 test from FontStorageTest
[ RUN      ] FontStorageTest.WritesTextThroughRegisteredFont
[EXEPT] font_storage.cpp              | getFontId                     [27  ]: No font with nickname missing
[       OK ] FontStorageTest.WritesTextThroughRegisteredFont (0 ms)
[----------] 1 test from FontStorageTest (0 ms total)

[----------] 5 tests from PairGeometryTest
[ RUN      ] PairGeometryTest.AddsCoordinates
[       OK ] PairGeometryTest.AddsCoordinates (0 ms)
[ RUN      ] PairGeometryTest.SubtractsCoordinates
[       OK ] PairGeometryTest.SubtractsCoordinates (0 ms)
[ RUN      ] PairGeometryTest.DivisionReturnsFloatingPointPair
[       OK ] PairGeometryTest.DivisionReturnsFloatingPointPair (0 ms)
[ RUN      ] PairGeometryTest.CreatesVulkanExtent
[       OK ] PairGeometryTest.CreatesVulkanExtent (0 ms)
[ RUN      ] PairGeometryTest.InsideRequiresBothComponentsToBeGreater
[       OK ] PairGeometryTest.InsideRequiresBothComponentsToBeGreater (0 ms)
[----------] 5 tests from PairGeometryTest (1 ms total)

[----------] 1 test from SpriteFixture
[ RUN      ] SpriteFixture.SpriteBuildsViewAndPushData
[TRACE] instance.cpp                  | create                        [20  ]: Start vulkan instance initialization
Validation Warning: [ VALIDATION-SETTINGS ] | MessageID = 0x7f1922d7
vkCreateInstance(): Both GPU Assisted Validation and Normal Core Check Validation are enabled, this is not recommend as it  will be very slow. Once all errors in Core Check are solved, please disable, then only use GPU-AV for best performance.

Validation Warning: [ BestPractices-specialuse-extension ] | MessageID = 0x675dc32e
vkCreateInstance(): Attempting to enable extension VK_EXT_debug_utils, but this extension is intended to support use by applications when debugging and it is strongly recommended that it be otherwise avoided.
[TRACE] instance.cpp                  | create                        [20  ]:   End vulkan instance initialization
[TRACE] debug_callback.cpp            | subscribe                     [88  ]: Start Subscribe to debug message callback function
[TRACE] debug_callback.cpp            | subscribe                     [88  ]:   End Subscribe to debug message callback function
[TRACE] device.cpp                    | create                        [30  ]: Start logical device initialization
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Attempting to enable deprecated extension VK_KHR_shader_draw_parameters, but this extension has been promoted to 1.1.0 (0x00401000).
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing fragmentStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing vertexPipelineStoresAndAtomics to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Forcing shaderInt64 to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceTimelineSemaphoreFeatures to pNext with timelineSemaphore set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceVulkanMemoryModelFeatures to pNext with vulkanMemoryModel and vulkanMemoryModelDeviceScope set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceBufferDeviceAddressFeatures to pNext with bufferDeviceAddress set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDeviceScalarBlockLayoutFeatures to pNext with scalarBlockLayout set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Adding a VkPhysicalDevice8BitStorageFeatures to pNext with storageBuffer8BitAccess set to VK_TRUE
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan validation log: vkCreateDevice(): Internal Warning: Ray Query validation option was enabled, but the rayQuery feature was not supported [Disabling gpuav_validate_ray_query]
[TRACE] device.cpp                    | create                        [30  ]:   End logical device initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]: Start get queue initialization
[TRACE] queue.cpp                     | getQueue                      [25  ]:   End get queue initialization
[TRACE] queue.cpp                     | Queue                         [13  ]: Start queue fences & semaphores initialization
[TRACE] queue.cpp                     | Queue                         [13  ]:   End queue fences & semaphores initialization
[TRACE] command_pool.cpp              | create                        [24  ]: Start command pool initialization
[TRACE] command_pool.cpp              | create                        [24  ]:   End command pool initialization
[TRACE] base_buffer.cpp               | BaseBuffer                    [14  ]: Start base buffer (memory allocation) creation
[TRACE] base_buffer.cpp               | BaseBuffer                    [14  ]:   End base buffer (memory allocation) creation
[TRACE] staging_buffer.cpp            | StagingBuffer                 [9   ]: Start staging buffer creation
[TRACE] base_buffer.cpp               | BaseBuffer                    [14  ]: Start base buffer (memory allocation) creation
[TRACE] base_buffer.cpp               | BaseBuffer                    [14  ]:   End base buffer (memory allocation) creation
[TRACE] staging_buffer.cpp            | StagingBuffer                 [9   ]:   End staging buffer creation
[WARN ] debug_callback.cpp            | debugCallback                 [43  ]: Vulkan performance log: vkBindImageMemory(): Trying to bind VkImage 0x5390000000539 to a memory block which is fully consumed by the image. The required size of the allocation is 256, but smaller images like this should be sub-allocated from larger memory blocks. (Current threshold is 1048576 bytes)
[       OK ] SpriteFixture.SpriteBuildsViewAndPushData (66 ms)
[----------] 1 test from SpriteFixture (67 ms total)

[----------] 2 tests from AnimationFixture
[ RUN      ] AnimationFixture.DrawsUVScalerAndOffsetForEachFrame
[       OK ] AnimationFixture.DrawsUVScalerAndOffsetForEachFrame (0 ms)
[ RUN      ] AnimationFixture.CurrentFrameLookupReturnsRequestedFrame
[       OK ] AnimationFixture.CurrentFrameLookupReturnsRequestedFrame (0 ms)
[----------] 2 tests from AnimationFixture (0 ms total)

[----------] Global test environment tear-down
[==========] 23 tests from 9 test suites ran. (567 ms total)
[  PASSED  ] 23 tests.
PS D:\projects\game\bin> 
