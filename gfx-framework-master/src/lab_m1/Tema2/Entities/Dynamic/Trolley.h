#pragma once

#include "lab_m1/Tema2/Entities/Static/GameObject.h"
#include <unordered_map>
#include <string>

namespace m1
{
    class Trolley : public GameObject
    {
    public:
        Trolley(glm::vec3 startPosition);
        ~Trolley();

        void RenderComposite(Shader* shader, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, std::unordered_map<std::string, Mesh*>& meshes);

        void Update(float deltaTimeSeconds) override;
        void StartRepairAnimation();

        void Move(float deltaX, float deltaZ);


        void RenderPart(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, glm::vec3 color);

        float pumpAngle;
        bool isRepairing;
        float repairTimer;
    };
}