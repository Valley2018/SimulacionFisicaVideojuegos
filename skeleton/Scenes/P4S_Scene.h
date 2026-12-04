#pragma once

#include "Scene.h"
#include "../Muelles/Muelle.h"
#include "../Muelles/ElasticBand.h"
#include "../Force/BuoyancyFG.h"
#include "../Particle/Particle.h"
#include <vector>
#include <stdexcept>

//Escena 8 (Práctica 4): Se carga con la tecla 8
class P4S_Scene : public Scene {
public:
    explicit P4S_Scene(std::string name) : Scene(std::move(name)) {}

    void init() override {
        display_text = "";

        //Muelle que une un objeto y un punto estático (con amortiguamiento y gravedad)
        muelle = new Muelle(Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, -1.0f, 0.0f), 8, Muelle::NORMAL, 6.0f, 1.0f);
       //Dos objetos móviles unidos por un muelle
        muelleDoble = new Muelle(Vector3D(14.0f, 0.0f, 0.0f), Vector3D(16.0f, 0.0f, 0.0f), 10, Muelle::DOBLE, 6.0f);

        //Goma elástica
        goma = new ElasticBand(Vector3D(-20, 4, 0), Vector3D(20, 4, 0), 50.0);


        //Flotación
        //Objeto que flota
        object = new Particle(Vector3D(50, -9.5, 0), Vector3D(0, 0, 0), Vector3D(0, 0, 0), 1.0f, 500.0f, -1.0f, 0.5f, Vector4(1, 1, 1, 1), Particle::BOX);
        //Partícula que simula el líquido
        liquid = new Particle(Vector3D(50, -10, 0), Vector3D(0, 0, 0), Vector3D(0, 0, 0), 1.0f, 2.0f, -1.0f, 10.0f, Vector4(0, 0, 1, 1), Particle::BOX, physx::PxQuat(physx::PxIdentity), 0.5);

        bfg = new BuoyancyFG(1.0f, 1.0f, 1000.0f, liquid);

        gfg = new GravityGen();
        gfg->setForce(object);

        physx::PxShape* floor = CreateShape(physx::PxBoxGeometry(100, 1, 100));
        floorTransform = physx::PxTransform(Vector3D(0, -20, 0));
        renderItem = new RenderItem(floor, &floorTransform, Vector4(1.0f, 1.0f, 1.0f, 1.0f));
    }

    //Actualizar la partícula
    void update(double dt) override {
        muelle->update(dt);
        muelleDoble->update(dt);
        goma->update(dt);

        bfg->setForce(object);
        object->addForce(gfg->getForce());
        object->integrateSemi(dt);

        display_text = "Volumen objeto: " + std::to_string(bfg->getObjectVolume());
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        if (key == 'j') bfg->setObjectVolume(0.2f);
        else if (key == 'h') bfg->setObjectVolume(-0.2f);
        muelle->keyPress(key);
        muelleDoble->keyPress(key);
        goma->keyPress(key);

        bfg->keyPressed(key);
        gfg->keyPressed(key);
    }

    //Liberar la partícula
    void cleanup() override {
        delete muelle;
        delete muelleDoble;
        delete goma;

        delete object;
        delete liquid;
        delete bfg;
        delete gfg;

        if (renderItem) {
            renderItem->release();
            renderItem = nullptr;
        }
    }

private:
    Muelle* muelle;
    Muelle* muelleDoble;

    ElasticBand* goma;

    Particle* liquid;
    Particle* object;
    BuoyancyFG* bfg;
    GravityGen* gfg;

    physx::PxTransform floorTransform;
    RenderItem* renderItem;
};