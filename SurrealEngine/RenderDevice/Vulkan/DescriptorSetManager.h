#pragma once

#include "SceneTextures.h"
#include <unordered_map>
#include <surrealgpu/vulkanbuilders.h>

class VulkanRenderDevice;
class CachedTexture;
struct PresentEffectsUBO;

struct TexDescriptorKey
{
	TexDescriptorKey(CachedTexture* tex, CachedTexture* lightmap, CachedTexture* detailtex, CachedTexture* macrotex, uint32_t sampler) : tex(tex), lightmap(lightmap), detailtex(detailtex), macrotex(macrotex), sampler(sampler) { }

	bool operator==(const TexDescriptorKey& other) const
	{
		return tex == other.tex && lightmap == other.lightmap && detailtex == other.detailtex && macrotex == other.macrotex && sampler == other.sampler;
	}

	bool operator<(const TexDescriptorKey& other) const
	{
		if (tex != other.tex)
			return tex < other.tex;
		else if (lightmap != other.lightmap)
			return lightmap < other.lightmap;
		else if (detailtex != other.detailtex)
			return detailtex < other.detailtex;
		else if (macrotex != other.macrotex)
			return macrotex < other.macrotex;
		else
			return sampler < other.sampler;
	}

	CachedTexture* tex;
	CachedTexture* lightmap;
	CachedTexture* detailtex;
	CachedTexture* macrotex;
	uint32_t sampler;
};

template<> struct std::hash<TexDescriptorKey>
{
	std::size_t operator()(const TexDescriptorKey& k) const
	{
		return (((std::size_t)k.tex ^ (std::size_t)k.lightmap));
	}
};

class DescriptorSetManager
{
public:
	DescriptorSetManager(VulkanRenderDevice* renderer);
	~DescriptorSetManager();

	void ClearCache();

	bool IsTextureArrayFull() const;
	int GetTextureArrayIndex(uint32_t PolyFlags, CachedTexture* tex, int clampMode = 0);
	VulkanDescriptorSet* GetLegacyTextureSet(uint32_t PolyFlags, CachedTexture* tex, CachedTexture* lightmap, CachedTexture* macrotex, CachedTexture* detailtex, int clampBase, CachedTexture* shadow0, CachedTexture* shadow1, bool detailClamp);

	VulkanDescriptorSet* GetBindlessSet() { return Textures.BindlessSet.get(); }
	VulkanDescriptorSet* GetPresentSet() { return Present.Set.get(); }
	VulkanDescriptorSet* GetSgsr2ResolveSet(int idx) { return Present.Sgsr2ResolveSet[idx & 1].get(); }
	VulkanDescriptorSet* GetSgsr2PresentSet(int idx) { return Present.Sgsr2PresentSet[idx & 1].get(); }
	VulkanDescriptorSet* GetSsaoSet() { return Ssao.Set.get(); }
	VulkanDescriptorSet* GetBloomPPImageSet() { return Bloom.PPImageSet.get(); }
	VulkanDescriptorSet* GetBloomVTextureSet(int level) { return Bloom.VTextureSets[level].get(); }
	VulkanDescriptorSet* GetBloomHTextureSet(int level) { return Bloom.HTextureSets[level].get(); }

	void UpdateBindlessSet();
	void UpdateFrameDescriptors();

	static constexpr int DefaultMaxBindlessTextures = 16536;
	int MaxBindlessTextures = DefaultMaxBindlessTextures;

	VulkanDescriptorSetLayout* GetTextureBindlessLayout() { return Textures.BindlessLayout.get(); }
	VulkanDescriptorSetLayout* GetMeshLightLayout() { return MeshLightLayout.get(); }
	VulkanDescriptorSetLayout* GetPresentLayout() { return Present.Layout.get(); }
	VulkanBuffer* GetPresentReprojectBuffer() { return Present.ReprojectBuffer.get(); }
	VulkanDescriptorSetLayout* GetSsaoLayout() { return Ssao.Layout.get(); }
	VulkanDescriptorSetLayout* GetBloomLayout() { return Bloom.Layout.get(); }
	PresentEffectsUBO* PresentEffectsData = nullptr;

private:
	std::unique_ptr<VulkanDescriptorSetLayout> MeshLightLayout;
	std::unique_ptr<VulkanDescriptorPool> MeshLightPool;
	void CreateMeshLightSets();
	void CreateBindlessTextureSet();
	void CreatePresentLayout();
	void CreatePresentSet();
	void CreateSsaoLayout();
	void CreateSsaoSet();
	void CreateBloomLayout();
	void CreateBloomSets();

	VulkanRenderDevice* renderer = nullptr;

	struct LegacyTexKey
	{
		VkImageView views[6] = {};
		VkSampler samplers[6] = {};
		bool operator==(const LegacyTexKey& o) const
		{
			for (int i = 0; i < 6; ++i)
				if (views[i] != o.views[i] || samplers[i] != o.samplers[i]) return false;
			return true;
		}
	};
	struct LegacyTexKeyHash
	{
		size_t operator()(const LegacyTexKey& k) const
		{
			size_t h = 14695981039346656037ull;
			for (int i = 0; i < 6; ++i)
			{
				h ^= (size_t)k.views[i]; h *= 1099511628211ull;
				h ^= (size_t)k.samplers[i]; h *= 1099511628211ull;
			}
			return h;
		}
	};

	struct
	{
		std::unique_ptr<VulkanDescriptorSetLayout> BindlessLayout;
		std::unique_ptr<VulkanDescriptorPool> BindlessPool;
		std::unique_ptr<VulkanDescriptorSet> BindlessSet;
		WriteDescriptors WriteBindless;
		int NextBindlessIndex = 0;
		std::vector<std::unique_ptr<VulkanDescriptorPool>> LegacyPools;
		std::unordered_map<LegacyTexKey, std::unique_ptr<VulkanDescriptorSet>, LegacyTexKeyHash> LegacySets;
		int LegacyPoolUsed = 0;
	} Textures;

	struct
	{
		std::unique_ptr<VulkanDescriptorSetLayout> Layout;
		std::unique_ptr<VulkanDescriptorPool> Pool;
		std::unique_ptr<VulkanDescriptorSet> Set;
		std::unique_ptr<VulkanDescriptorSet> Sgsr2ResolveSet[2];
		std::unique_ptr<VulkanDescriptorSet> Sgsr2PresentSet[2];
		std::unique_ptr<VulkanBuffer> ReprojectBuffer;
	} Present;

	struct
	{
		std::unique_ptr<VulkanDescriptorSetLayout> Layout;
		std::unique_ptr<VulkanDescriptorPool> Pool;
		std::unique_ptr<VulkanDescriptorSet> Set;
	} Ssao;

	struct
	{
		std::unique_ptr<VulkanDescriptorSetLayout> Layout;
		std::unique_ptr<VulkanDescriptorPool> Pool;
		std::unique_ptr<VulkanDescriptorSet> VTextureSets[NumBloomLevels];
		std::unique_ptr<VulkanDescriptorSet> HTextureSets[NumBloomLevels];
		std::unique_ptr<VulkanDescriptorSet> PPImageSet;
	} Bloom;
};
