#ifndef MATERIAL_SHADER_H
#define MATERIAL_SHADER_H

#include "raylib.h"

#include <string>
#include <unordered_map>

class MaterialShader {
private:
    Shader shader{ 0 };
    std::unordered_map<std::string, int> locs;

    int GetLoc(const std::string& name);

public:
    MaterialShader(const char* vsPath, const char* fsPath);

    ~MaterialShader();

    void AttachTo(Model& model) const;
    void AttachTo(std::initializer_list<Model*> models) const;
    void AttachTo(Model& model, Color diffuseColor = WHITE) const;
    void AttachTo(Model& model, Texture2D diffuseTex, int slot = MATERIAL_MAP_DIFFUSE, Color diffuseColor = WHITE) const;
    void AttachTo(std::initializer_list<std::pair<Model*, Color>> entries) const;

    void SetVec3(const std::string& name, Vector3 val);
    void SetInt(const std::string& name, int val);
    void SetFloat(const std::string& name, float val);
    void SetTexture(const std::string& name, Texture2D tex);

    void AttachDecal(Model& model, Texture2D decalTex, Color diffuseColor = WHITE, const std::string& decalUniformName = "decalTex");

    Shader GetRaw() const;
};

struct SceneLighting {
    void ApplyTo(std::initializer_list<MaterialShader*> shaders, Vector3 lightPos, Vector3 cameraPos, float ambientStrength) const {
        for (MaterialShader* s : shaders) {
            s->SetVec3("lightPos", lightPos);
            s->SetVec3("viewPos", cameraPos);
            s->SetFloat("ambientStrength", ambientStrength);
        }
    }
};

#endif