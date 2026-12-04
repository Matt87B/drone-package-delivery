#include "raylib.h"

#include "material_shader.h"

#include <string>
#include <unordered_map>

MaterialShader::MaterialShader(const char* vsPath, const char* fsPath) { shader = LoadShader(vsPath, fsPath); }

MaterialShader::~MaterialShader() { if (shader.id > 0) UnloadShader(shader); }

void MaterialShader::AttachTo(Model& model) const {
    model.materials[0].shader = shader;
}

void MaterialShader::AttachTo(Model& model, Color diffuseColor) const {
    model.materials[0].shader = shader;
    model.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = diffuseColor;
}

void MaterialShader::AttachTo(Model& model, Texture2D diffuseTex, int slot, Color diffuseColor) const {
    model.materials[0].shader = shader;
    model.materials[0].maps[slot].texture = diffuseTex;
    model.materials[0].maps[slot].color = diffuseColor;
}

void MaterialShader::AttachTo(std::initializer_list<Model*> models) const {
    for (Model* m : models) { m->materials[0].shader = shader; }
}

void MaterialShader::AttachTo(std::initializer_list<std::pair<Model*, Color>> entries) const {
    for (auto [model, color] : entries) {
        AttachTo(*model, color);
    }
}

void MaterialShader::SetVec3(const std::string& name, Vector3 val) { SetShaderValue(shader, GetLoc(name), &val, SHADER_UNIFORM_VEC3); }
void MaterialShader::SetInt(const std::string& name, int val) { SetShaderValue(shader, GetLoc(name), &val, SHADER_UNIFORM_INT); }
void MaterialShader::SetFloat(const std::string& name, float val) { SetShaderValue(shader, GetLoc(name), &val, SHADER_UNIFORM_FLOAT); }
void MaterialShader::SetTexture(const std::string& name, Texture2D tex) { SetShaderValueTexture(shader, GetLoc(name), tex); }

void MaterialShader::AttachDecal(Model& model, Texture2D decalTex, Color diffuseColor, const std::string& decalUniformName) {
    AttachTo(model, diffuseColor);
    model.materials[0].maps[MATERIAL_MAP_EMISSION].texture = decalTex;
    SetTexture(decalUniformName, decalTex);
}

Shader MaterialShader::GetRaw() const { return shader; }

int MaterialShader::GetLoc(const std::string& name) {
    auto it = locs.find(name);
    if (it != locs.end()) return it->second;
    int loc = GetShaderLocation(shader, name.c_str());
    locs[name] = loc;
    return loc;
}