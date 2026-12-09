#pragma once

#include "ShaderManager.h"

class VulkanRenderDevice;
struct SceneVertex;

class BufferManager
{
public:
	BufferManager(VulkanRenderDevice* renderer);
	~BufferManager();

	std::unique_ptr<VulkanBuffer> SceneVertexBuffer;
	std::unique_ptr<VulkanBuffer> SceneIndexBuffer;
	std::unique_ptr<VulkanBuffer> UploadBuffer;

	std::unique_ptr<VulkanBuffer> MeshLightBuffer;
	std::unique_ptr<VulkanDescriptorSet> MeshLightSet, ReflectionLightSet;
	MeshLightPacket* MeshLights = nullptr;
    std::unique_ptr<VulkanBuffer> ShadowLightingBuffer;
    ShadowLightingPacket* ShadowLighting = nullptr;
	static constexpr int MaxMeshLights = 4096;
	int MeshLightCount = 0;

	SceneVertex* SceneVertices = nullptr;
	uint32_t* SceneIndexes = nullptr;
	uint8_t* UploadData = nullptr;

#ifdef __ANDROID__
	// Right-size persistently-mapped buffers for 4-6 GB unified-memory mobile GPUs (e.g. Mali).
	static const int SceneVertexBufferSize = 256 * 1024;
	static const int SceneIndexBufferSize = 256 * 1024;
	static const int UploadBufferSize = 16 * 1024 * 1024;
#else
	static const int SceneVertexBufferSize = 1 * 1024 * 1024;
	static const int SceneIndexBufferSize = 1 * 1024 * 1024;
	static const int UploadBufferSize = 64 * 1024 * 1024;
#endif

private:
	void CreateSceneVertexBuffer();
	void CreateSceneIndexBuffer();
	void CreateUploadBuffer();

	VulkanRenderDevice* renderer = nullptr;
};
