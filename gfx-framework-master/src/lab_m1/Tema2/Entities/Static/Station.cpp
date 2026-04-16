#include "lab_m1/Tema2/Entities/Static/Station.h"

using namespace m1;

Station::Station(glm::vec3 position, glm::vec3 color, glm::vec3 scale)
{
    this->Set(position, glm::vec3(0), scale);
    this->color = color;
}

Station::~Station()
{
}

void Station::RenderMesh(const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    if (!mesh || !shader || !shader->program) return;

    shader->Use();

    // "isDamaged" settings applies only for the rail segments
    glUniform1i(glGetUniformLocation(shader->program, "isDamaged"), 0);

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

    glUniform3fv(glGetUniformLocation(shader->program, "object_color"), 1, glm::value_ptr(color));

    glm::mat4 modelMatrix = glm::mat4(1);
    modelMatrix *= transf3D::Translate(position.x, position.y, position.z);
    modelMatrix *= transf3D::Scale(scale.x, scale.y, scale.z);

    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    mesh->Render();
}