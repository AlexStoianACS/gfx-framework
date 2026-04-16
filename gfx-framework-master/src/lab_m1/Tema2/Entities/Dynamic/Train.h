#pragma once

#include "components/simple_scene.h"
#include "lab_m1/Tema2/Entities/Static/GameObject.h"
#include "lab_m1/Tema2/Entities/Static/Rail.h"
#include <vector>
#include <string>

namespace m1
{
    // base class for locomotive and wagons
    class TrainCar : public GameObject
    {
    public:
        TrainCar(int startRouteIndex);
        ~TrainCar() {}

        void UpdatePath(float deltaTime, float speed, const std::vector<glm::ivec2>& route);

        // function to render different components (engine, wheels, etc.)
        virtual void RenderComposite(Shader* shader, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, std::unordered_map<std::string, Mesh*>& meshes) {};

        glm::vec3 GetWorldPos(glm::ivec2 gridPos);
        float CalculateSegmentDistance(int index, const std::vector<glm::ivec2>& route);

        void RenderPart(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, glm::vec3 color);

    public:
        int currentRouteIndex;
        float progress;
        float distanceToNext;
    };


    class Locomotive : public TrainCar
    {
    public:
        Locomotive(int startRouteIndex) : TrainCar(startRouteIndex) {}

        void RenderComposite(Shader* shader, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, std::unordered_map<std::string, Mesh*>& meshes) override;
    };


    class Wagon : public TrainCar
    {
    public:
        Wagon(int startRouteIndex) : TrainCar(startRouteIndex) {}

        void RenderComposite(Shader* shader, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, std::unordered_map<std::string, Mesh*>& meshes) override;
    };


    class Train
    {
    public:
        Train(std::vector<glm::ivec2> route, float speed);
        ~Train();

        void Update(float deltaTimeSeconds, const std::vector<Rail*>& tracks);
        void Render(Shader* shader, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, std::unordered_map<std::string, Mesh*>& meshes);

        void SetRandomDestination(int totalStations);

    public:
        std::vector<glm::ivec2> route;
        std::vector<TrainCar*> cars;
        float speed;
        bool isBlocked;

        int targetStationID;
        float stationTimer;
        bool isWaitingAtStation;
    };
}