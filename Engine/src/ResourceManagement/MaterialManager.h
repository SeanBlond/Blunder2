#ifndef MATERIAL_MANAGER
#pragma once

#include <unordered_map>
#include <cstdlib>
#include "../Material/MaterialWrapper.h"

class MaterialManager
{
public:
    // Consgtructor & Deconstructor
    MaterialManager() {}
    ~MaterialManager() { cleanup(); }

    // Data management functions
    bool init(const std::string& projectRoot);
    void cleanup();

    // Material loading & saving
    void loadMaterialsFromFile();
    void saveMaterialsToFile();
    MaterialWrapper* createMaterialFromFilename(const std::string& filename, const uint16_t& key);
    void createMaterialShadercode(const uint16_t& key);

    // Materials map functions
    //bool addMaterial(Material* newMat);
    void createNewMaterial();
    void removeMaterial(uint16_t matKey);
    MaterialWrapper* getMaterial(uint16_t matKey);
    std::unordered_map<uint16_t, MaterialWrapper*>* getMaterialMap() { return &mpMaterialsMap; }

    // Filepath Getters
    std::string getMaterialFilepath(const std::string& materialFilename) const { return mProjectRootPath + MATERIALS_FILEPATH + materialFilename; }
    std::string getMaterialsListFilepath() const { return mProjectRootPath + MATERIALS_FILEPATH + "materialsList.txt"; }

    // Misc. Getters
    SDL_GPUGraphicsPipeline* getBasicPipeline() { return mpBasicPipeline; }

    // Behavior material map update function
    void updateBehaviorMaterialMap();

private:
    std::string mProjectRootPath = "";
    std::unordered_map<uint16_t, MaterialWrapper*> mpMaterialsMap;
    SDL_GPUGraphicsPipeline* mpBasicPipeline = nullptr;

    // Function for creating the basic pipeline
    SDL_GPUGraphicsPipeline* generateBasicPipeline();

    // Function for generating unique keys for newly created materials
    uint16_t generateNewKey();

    // Static string of the vertex shader
    inline static const char* FRAGMENT_SHADER_CODE =
        R"(
struct Input
{
    float4 ScreenPosition : SV_Position;
    float3 Position : POSITION0;
    float2 TexCoord : TEXCOORD0;
};

float4 main(Input input) : SV_Target0
{
    float checker = (floor(input.TexCoord.x * 4.0) + floor(input.TexCoord.y * 4.0)) % 2.0;
    float checkerBoard = lerp(0.7, 0.9, checker);
    return float4(checkerBoard, checkerBoard, checkerBoard, 1.0);
}
)";

    const std::string MATERIALS_FILEPATH = "Materials/";
    const std::string SHADERS_FILEPATH = "Shaders/";
};

#endif // !MATERIAL_MANAGER
