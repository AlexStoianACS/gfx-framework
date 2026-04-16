#pragma once

#include <string>
#include <vector>

#include "utils/glm_utils.h"
#include "utils/math_utils.h"
#include "core/gpu/mesh.h"
#include "core/gpu/shader.h"
#include "lab_m1/Tema2/Utils/transf3D.h"

namespace m1
{
    class GameObject
    {
    public:

        GameObject()
        {
            Set(glm::vec3(0), glm::vec3(0), glm::vec3(1));
        }

        GameObject(glm::vec3 position, glm::vec3 rotation, glm::vec3 scale)
        {
            Set(position, rotation, scale);
        }

        virtual ~GameObject() {}

        void Set(const glm::vec3& position, glm::vec3 rotation, glm::vec3 scale)
        {
            this->position = position;
            this->rotation = rotation;
            this->scale = scale;

            mesh = nullptr;
            shader = nullptr;
        }

        virtual void Update(float deltaTimeSeconds) {}
        virtual void RenderMesh(const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix) {}

        bool CheckCollision(GameObject* other, float marginX = 0.0f, float marginY = 0.0f, float marginZ = 0.0f)
        {
            glm::vec3 myMin = this->position - (this->scale * 0.5f) - glm::vec3(marginX, marginY, marginZ);
            glm::vec3 myMax = this->position + (this->scale * 0.5f) + glm::vec3(marginX, marginY, marginZ);

            glm::vec3 otherMin = other->position - (other->scale * 0.5f);
            glm::vec3 otherMax = other->position + (other->scale * 0.5f);

            bool collisionX = (myMin.x <= otherMax.x) && (myMax.x >= otherMin.x);
            bool collisionY = (myMin.y <= otherMax.y) && (myMax.y >= otherMin.y);
            bool collisionZ = (myMin.z <= otherMax.z) && (myMax.z >= otherMin.z);

            return collisionX && collisionY && collisionZ;
        }

        glm::vec3 position;
        glm::vec3 rotation;
        glm::vec3 scale;

        Mesh* mesh;
        Shader* shader;

    };
} // namespace m1