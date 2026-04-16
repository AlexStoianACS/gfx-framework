#include "lab_m1/Tema2/Entities/Static/Rail.h"
#include "core/engine.h" 

using namespace m1;

Rail::Rail(glm::vec3 start, glm::vec3 end, RailType type)
{
    this->startPosition = start;
    this->endPosition = end;

    this->type = type;

    this->next = nullptr;

    this->isDamaged = false;
    this->station = 0;

    glm::vec3 diff = end - start;
    float len = glm::length(diff);

    glm::vec3 centerPosition = (start + end) * 0.5f;
    glm::vec3 rotationValue = glm::vec3(0, atan2(diff.x, diff.z), 0);
    glm::vec3 scaleValue = glm::vec3(0.5f, 0.1f, len);

    this->Set(centerPosition, rotationValue, scaleValue);
}

Rail::~Rail()
{
}

void Rail::RenderMesh(const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    if (!mesh || !shader || !shader->program)
        return;

    shader->Use();

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

    glUniform1i(glGetUniformLocation(shader->program, "isDamaged"), isDamaged ? 1 : 0);

    float time = (float)Engine::GetElapsedTime();
    glUniform1f(glGetUniformLocation(shader->program, "time"), time);

    glm::mat4 modelMatrix = glm::mat4(1);
    modelMatrix *= transf3D::Translate(position.x, position.y, position.z);
    modelMatrix *= transf3D::RotateOY(rotation.y);

    if (type == RailType::NORMAL)
    {
        glm::vec3 color = glm::vec3(0, 0, 0);
        glUniform3fv(glGetUniformLocation(shader->program, "object_color"), 1, glm::value_ptr(color));

        modelMatrix *= transf3D::Scale(0.5f, 0.5f, scale.z);
        glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));
        mesh->Render();
    }
    else if (type == RailType::BRIDGE)
    {
        float width = 0.3f;

        for (int i = 0; i < 4; i++)
        {
            glm::vec3 color;
            if (i % 2 == 0)
            {
                color = glm::vec3(1, 0, 0);
            }
            else
            {
                color = glm::vec3(0, 0, 0);
            }

            glUniform3fv(glGetUniformLocation(shader->program, "object_color"), 1, glm::value_ptr(color));

            float offsetX = (i - 1.5f) * width;

            glm::mat4 segmentModel = modelMatrix;
            segmentModel *= transf3D::Translate(offsetX, 0, 0);
            segmentModel *= transf3D::Scale(width, 0.2f, scale.z);

            glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(segmentModel));

            mesh->Render();
        }
    }
    else if (type == RailType::TUNNEL)
    {
        float segmentLength = scale.z / 4.0f;

        for (int i = 0; i < 4; i++)
        {
            glm::vec3 color;
            if (i % 2 == 0)
            {
                color = glm::vec3(0.3f, 0.3f, 0.3f);
            }
            else
            {
                color = glm::vec3(0.1f, 0.1f, 0.1f);
            }

            glUniform3fv(glGetUniformLocation(shader->program, "object_color"), 1, glm::value_ptr(color));

            float offsetZ = (i - 1.5f) * segmentLength;

            glm::mat4 segmentModel = modelMatrix;
            segmentModel *= transf3D::Translate(0, 0, offsetZ);
            segmentModel *= transf3D::Scale(0.6f, 0.6f, segmentLength);

            glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(segmentModel));

            mesh->Render();
        }
    }
}