#pragma once
#pragma once

#include "Scene.h"
#include "../Particle/Particle.h"
#include <vector>
#include <stdexcept>

//Escena 9 (Práctica 5): Se carga con la tecla 9
class P5S_Scene : public Scene {
public:
    explicit P5S_Scene(std::string name) : Scene(std::move(name)) {}

    void init() override {
        display_text = "";

        physx::PxShape* floor = CreateShape(physx::PxBoxGeometry(100, 1, 100));
        floorTransform = physx::PxTransform(Vector3D(0, -20, 0));
        renderItem = new RenderItem(floor, &floorTransform, Vector4(1.0f, 1.0f, 1.0f, 1.0f));
    }

    //Actualizar la partícula
    void update(double dt) override {
       
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        
    }

    //Liberar la partícula
    void cleanup() override {
      

        if (renderItem) {
            renderItem->release();
            renderItem = nullptr;
        }
    }

private:
    physx::PxTransform floorTransform;
    RenderItem* renderItem;
};