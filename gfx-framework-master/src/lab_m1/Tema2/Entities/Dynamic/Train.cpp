#include "lab_m1/Tema2/Entities/Dynamic/Train.h"
#include <iostream>

using namespace m1;

const float CELL_SIZE = 4.0f;
const int GRID_SIZE = 10;
const float OFFSET = (GRID_SIZE * CELL_SIZE) / 2.0f - (CELL_SIZE / 2.0f);


TrainCar::TrainCar(int startRouteIndex)
{
    this->currentRouteIndex = startRouteIndex;
    this->progress = 0;
    this->distanceToNext = 1.0f;

    this->rotation = glm::vec3(0);
    this->position = glm::vec3(0);
    this->scale = glm::vec3(1);
}

glm::vec3 TrainCar::GetWorldPos(glm::ivec2 gridPos)
{
    float x = gridPos.y * CELL_SIZE - OFFSET;
    float z = gridPos.x * CELL_SIZE - OFFSET;

    return glm::vec3(x, 0.0f, z);
}

float TrainCar::CalculateSegmentDistance(int index, const std::vector<glm::ivec2>& route)
{
    int nextIndex = (index + 1) % route.size();
    return glm::distance(GetWorldPos(route[index]), GetWorldPos(route[nextIndex]));
}


void TrainCar::UpdatePath(float deltaTime, float speed, const std::vector<glm::ivec2>& route)
{
    this->progress += (speed * deltaTime) / distanceToNext;
 
    if (this->progress >= 1.0f)
    {
        this->progress -= 1.0f;
 
        this->currentRouteIndex = (this->currentRouteIndex + 1) % route.size();

        this->distanceToNext = CalculateSegmentDistance(currentRouteIndex, route);
    }

    int nextIndex = (currentRouteIndex + 1) % route.size();

    glm::vec3 startPos = GetWorldPos(route[currentRouteIndex]);
    glm::vec3 endPos = GetWorldPos(route[nextIndex]);

    this->position = glm::mix(startPos, endPos, this->progress);

    glm::vec3 dir = endPos - startPos;
    this->rotation.y = atan2(dir.x, dir.z);

}

void TrainCar::RenderPart(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, glm::vec3 color)
{
    if (!mesh || !shader || !shader->program)
        return;

    shader->Use();

    glUniform1i(glGetUniformLocation(shader->program, "isDamaged"), 0);

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    glUniform3fv(glGetUniformLocation(shader->program, "object_color"), 1, glm::value_ptr(color));

    mesh->Render();
}


void Locomotive::RenderComposite(Shader* shader, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, std::unordered_map<std::string, Mesh*>& meshes)
{
    glm::mat4 modelMatrix;

    float bodyWidth = 1.3f;
    float bodyHeight = 1.8f;
    float bodyLength = 1.2f;

    float engineWidth = bodyWidth;
    float engineHeight = 0.6f;
    float engineLength = 3.5f;

    float wheelRadius = 0.4f;
    float wheelWidth = 0.2f;
    float wheelDiameter = wheelRadius * 2.0f;
    float spacing = wheelDiameter + 0.1f;

    float totalLen = bodyLength + engineLength - 0.4f;
    float startZ = -1.2f;
    int numWheels = (int)(totalLen / spacing);

    // render wheels
    std::vector<float> wheelZPositions;

    for (int i = 0; i < numWheels; i++) {
        wheelZPositions.push_back(startZ + i * spacing);
    }

    // extra front wheel pair
    wheelZPositions.push_back(2.8f);

    for (float currentZ : wheelZPositions)
    {
        for (int xSide = -1; xSide <= 1; xSide += 2)
        {

            modelMatrix = glm::mat4(1);
            modelMatrix = glm::translate(modelMatrix, this->position);
            modelMatrix = glm::rotate(modelMatrix, this->rotation.y, glm::vec3(0, 1, 0));
            modelMatrix = glm::translate(modelMatrix, glm::vec3(xSide * 0.7f, wheelRadius, currentZ));
            modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(0, 0, 1));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(wheelRadius, wheelWidth, wheelRadius));

            RenderPart(meshes["cylinder"], shader, modelMatrix, viewMatrix, projectionMatrix, glm::vec3(1, 0, 0));
        }
    }

    // cabin
    {
        modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, this->position);
        modelMatrix = glm::rotate(modelMatrix, this->rotation.y, glm::vec3(0, 1, 0));
        float cabinY = wheelRadius + (bodyHeight / 2.0f);
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, cabinY + 0.1f, -0.8f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(bodyWidth, bodyHeight, bodyLength));

        RenderPart(meshes["cube"], shader, modelMatrix, viewMatrix, projectionMatrix, glm::vec3(0, 1, 0));
    }

    // engine
    {
        modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, this->position);
        modelMatrix = glm::rotate(modelMatrix, this->rotation.y, glm::vec3(0, 1, 0));
        float engineZ = -0.8f + (bodyLength / 2.0f) + (engineLength / 2.0f);
        float engineY = wheelRadius + (engineHeight / 2.0f);
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, engineY + 0.1f, engineZ));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(engineWidth, engineHeight, engineLength));

        RenderPart(meshes["cube"], shader, modelMatrix, viewMatrix, projectionMatrix, glm::vec3(0, 0, 1));
    }
}


void Wagon::RenderComposite(Shader* shader, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, std::unordered_map<std::string, Mesh*>& meshes)
{
    glm::mat4 modelMatrix;
    float wheelRadius = 0.35f;
    glm::vec3 wheelColor = glm::vec3(1, 0, 0);

    // wheels
    for (int zPos = -1; zPos <= 1; zPos += 2)
    {
        for (int xSide = -1; xSide <= 1; xSide += 2)
        {
            modelMatrix = glm::mat4(1);
            modelMatrix = glm::translate(modelMatrix, this->position);
            modelMatrix = glm::rotate(modelMatrix, this->rotation.y, glm::vec3(0, 1, 0));
            modelMatrix = glm::translate(modelMatrix, glm::vec3(xSide * 0.7f, wheelRadius, zPos * 0.8f));
            modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(0, 0, 1));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(wheelRadius, 0.2f, wheelRadius));

            RenderPart(meshes["cylinder"], shader, modelMatrix, viewMatrix, projectionMatrix, wheelColor);
        }
    }

    // body
    {
        modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, this->position);
        modelMatrix = glm::rotate(modelMatrix, this->rotation.y, glm::vec3(0, 1, 0));
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 1.2f, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(1.3f, 1.2f, 2.5f));

        RenderPart(meshes["cube"], shader, modelMatrix, viewMatrix, projectionMatrix, glm::vec3(0, 1, 0));
    }
}


Train::Train(std::vector<glm::ivec2> route, float speed)
{
    this->route = route;
    this->speed = speed;

    this->isWaitingAtStation = false;
    this->targetStationID = -1;
    this->stationTimer = 0.0f;

    Locomotive* locomotive = new Locomotive(3);
    cars.push_back(locomotive);

    Wagon* wagon1 = new Wagon(2);
    cars.push_back(wagon1);

    Wagon* wagon2 = new Wagon(1);
    cars.push_back(wagon2);

    Wagon* wagon3 = new Wagon(0);
    cars.push_back(wagon3);
}

Train::~Train()
{
}

void Train::SetRandomDestination(int totalStations)
{
    int newStation;

    do
    {
        newStation = (rand() % totalStations) + 1;
    } while (newStation == targetStationID);

    targetStationID = newStation;
}

void Train::Update(float deltaTime, const std::vector<Rail*>& tracks)
{

    isBlocked = false;

    if (isWaitingAtStation)
    {
        stationTimer += deltaTime;

        if (stationTimer >= 5.0f)
        {
            isWaitingAtStation = false;
            stationTimer = 0.0f;

            SetRandomDestination(3);
        }

        return;
    }


    TrainCar* locomotive = cars[0];

    int currentTrackIndex = locomotive->currentRouteIndex;
    int nextTrackIndex = (currentTrackIndex + 1) % tracks.size();

    if (tracks[nextTrackIndex]->isDamaged)
    {
        isBlocked = true;
        return;
    }
   

    Rail* currentRail = tracks[currentTrackIndex];

    if (currentRail->station == targetStationID)
    {
        isWaitingAtStation = true;
        return;
    }


    for (auto* car : cars)
    {
        car->UpdatePath(deltaTime, speed, route);
    }
}

void Train::Render(Shader* shader, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, std::unordered_map<std::string, Mesh*>& meshes)
{
    for (auto* car : cars)
    {
        car->RenderComposite(shader, viewMatrix, projectionMatrix, meshes);
    }
}