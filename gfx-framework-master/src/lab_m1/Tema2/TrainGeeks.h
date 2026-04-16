#pragma once

#include "components/simple_scene.h"
#include "lab_m1/Tema2/Utils/ViewCamera.h"
#include "lab_m1/Tema2/Entities/Static/Rail.h"
#include "lab_m1/Tema2/Entities/Static/Terrain.h"
#include "lab_m1/Tema2/Entities/Static/Station.h"
#include "lab_m1/Tema2/Entities/Dynamic/Train.h"
#include "lab_m1/Tema2/Entities/Dynamic/Trolley.h"


namespace m1
{
    class TrainGeeks : public gfxc::SimpleScene
    {
    public:
        TrainGeeks();
        ~TrainGeeks();

        void Init() override;

    private:
        void CreateMesh(const char* name, const std::vector<VertexFormat>& vertices, const std::vector<unsigned int>& indices);

        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        void RenderScene(glm::mat4 viewMatrix, glm::mat4 projectionMatrix);


    protected:
        glm::vec3 GetBoundaryPoint(glm::ivec2 current, glm::ivec2 neighbor, float CELL_SIZE, float offset);

        implemented::ViewCamera* camera;
        glm::mat4 projectionMatrix;

        float damageTimer;
        bool useTPP;

        std::vector<Rail*> tracks;
        std::vector<Terrain*> terrain;
        std::vector<Station*> stations;
        Train* train1;
        Train* train2;
        Trolley* trolley;

        bool isGameOver;
        float train1WaitTimer;
        float train2WaitTimer;

        float MAX_WAIT_TIME = 10.0f;
    };
}   // namespace m1
