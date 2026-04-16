#include "lab_m1/Tema2/Entities/Static/Terrain.h"

using namespace m1;

Terrain::Terrain(glm::vec3 position, TerrainType type)
{
    this->Set(position, glm::vec3(0), glm::vec3(4, 0.1, 4));
    this->type = type;
}

Terrain::~Terrain()
{
}

void Terrain::RenderMesh(const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    if (!mesh || !shader || !shader->program)
        return;

    shader->Use();

    glUniform1i(glGetUniformLocation(shader->program, "isDamaged"), 0);

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

    glm::vec3 color;
    if (type == TerrainType::PLAIN)
    {
        color = glm::vec3(0.1f, 0.8f, 0.2f);
    }
    else if (type == TerrainType::WATER)
    {
        color = glm::vec3(0.0f, 0.4f, 0.9f);
    }
    else if (type == TerrainType::MOUNTAIN)
    {
        color = glm::vec3(0.55f, 0.27f, 0.07f);
    }

    glUniform3fv(glGetUniformLocation(shader->program, "object_color"), 1, glm::value_ptr(color));

    glm::mat4 modelMatrix = glm::mat4(1);

    modelMatrix *= transf3D::Translate(position.x, position.y, position.z);
    modelMatrix *= transf3D::RotateOY(rotation.y);
    modelMatrix *= transf3D::Scale(scale.x, scale.y, scale.z);

    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    mesh->Render();
}