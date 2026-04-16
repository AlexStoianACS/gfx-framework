#include "lab_m1/Tema2/Entities/Dynamic/Trolley.h"

using namespace m1;

Trolley::Trolley(glm::vec3 startPosition) : GameObject()
{
    this->position = startPosition;
    this->rotation = glm::vec3(0, 0, 0);
    this->scale = glm::vec3(1, 1, 1);

    this->pumpAngle = 0.0f;
    this->isRepairing = false;
    this->repairTimer = 0.0f;
}

Trolley::~Trolley()
{
}


void Trolley::StartRepairAnimation()
{
    if (!isRepairing)
    {
        isRepairing = true;
        repairTimer = 0.0f;
    }
}

void Trolley::Update(float deltaTimeSeconds)
{
    if (isRepairing)
    {
        repairTimer += deltaTimeSeconds;

        this->pumpAngle = sin(repairTimer * 10.0f) * 0.5f;

        if (repairTimer >= 1.0f)
        {
            isRepairing = false;
            repairTimer = 0.0f;
            this->pumpAngle = 0.0f; 
        }
    }
}


void Trolley::RenderComposite(Shader* shader, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, std::unordered_map<std::string, Mesh*>& meshes)
{
    glm::mat4 modelMatrix;

    glm::vec3 colorChassis = glm::vec3(1.0f, 0.65f, 0.1f);
    glm::vec3 colorMetal = glm::vec3(0.25f, 0.25f, 0.25f);
    glm::vec3 colorHandles = glm::vec3(0.0f, 1, 0.0f);

    float wheelRadius = 0.25f;
    float wheelWidth = 0.15f;
    float platformY = wheelRadius + 0.1f;
    float pillarHeight = 0.8f;

    // wheels
    for (int zPos = -1; zPos <= 1; zPos += 2)
    {
        for (int xSide = -1; xSide <= 1; xSide += 2)
        {
            modelMatrix = glm::mat4(1);
            modelMatrix = glm::translate(modelMatrix, this->position);
            modelMatrix = glm::rotate(modelMatrix, this->rotation.y, glm::vec3(0, 1, 0));
            modelMatrix = glm::translate(modelMatrix, glm::vec3(xSide * 0.6f, wheelRadius, zPos * 0.6f));
            modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(0, 0, 1));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(wheelRadius, wheelWidth, wheelRadius));

            RenderPart(meshes["cylinder"], shader, modelMatrix, viewMatrix, projectionMatrix, colorMetal);
        }
    }

    // body
    {
        modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, this->position);
        modelMatrix = glm::rotate(modelMatrix, this->rotation.y, glm::vec3(0, 1, 0));
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, platformY, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(1.4f, 0.1f, 1.6f));

        RenderPart(meshes["cube"], shader, modelMatrix, viewMatrix, projectionMatrix, colorChassis);
    }

    // central pillar
    {
        modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, this->position);
        modelMatrix = glm::rotate(modelMatrix, this->rotation.y, glm::vec3(0, 1, 0));
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, platformY + (pillarHeight * 0.5f), 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.2f, pillarHeight, 0.2f));

        RenderPart(meshes["cube"], shader, modelMatrix, viewMatrix, projectionMatrix, colorMetal);
    }

    
    // lever
    glm::mat4 pivotMatrix = glm::mat4(1);
    pivotMatrix = glm::translate(pivotMatrix, this->position);
    pivotMatrix = glm::rotate(pivotMatrix, this->rotation.y, glm::vec3(0, 1, 0));
    pivotMatrix = glm::translate(pivotMatrix, glm::vec3(0, platformY + pillarHeight, 0));
    pivotMatrix = glm::rotate(pivotMatrix, this->pumpAngle, glm::vec3(1, 0, 0));

    // lever bar
    {
        modelMatrix = pivotMatrix;
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.1f, 0.1f, 1.8f));

        RenderPart(meshes["cube"], shader, modelMatrix, viewMatrix, projectionMatrix, colorMetal);
    }

    // handles
    for (int zPos = -1; zPos <= 1; zPos += 2)
    {
        modelMatrix = pivotMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 0, zPos * 0.8f));
        modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(0, 0, 1));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.06f, 0.6f, 0.06f));

        RenderPart(meshes["cylinder"], shader, modelMatrix, viewMatrix, projectionMatrix, colorHandles);
    }
}

void Trolley::RenderPart(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, glm::vec3 color)
{
    if (!mesh || !shader || !shader->program)
        return;

    shader->Use();

    glUniform1i(glGetUniformLocation(shader->program, "isDamaged"), 0);

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    GLint locColor = glGetUniformLocation(shader->program, "object_color");
    glUniform3fv(locColor, 1, glm::value_ptr(color));

    mesh->Render();
}

void Trolley::Move(float deltaX, float deltaZ)
{
    this->position.x += deltaX;
    this->position.z += deltaZ;
}