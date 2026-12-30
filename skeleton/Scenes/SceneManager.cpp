#include "SceneManager.h"
#include "../Vector3D.h"
#include <iostream>

// Solicita el cambio de escena. Si el nombre no está registrado, se escribe
// un error en stderr y la solicitud se ignora.
void SceneManager::changeScene(const std::string& name) {
    if (m_factories.find(name) == m_factories.end()) {
        std::cerr << "[SceneManager Error] Escena no registrada: " << name << "\n";
        return;
    }
    m_pendingSceneName = name;
    m_hasPendingChange = true;
}

// Realiza la transición a la escena pendiente: limpia la escena actual,
// crea la nueva usando la fábrica y la inicializa.
void SceneManager::applyPendingSceneChange() {
    if (!m_hasPendingChange) return;

    if (m_currentScene) {
        m_currentScene->cleanup();
    }

    m_currentScene = m_factories[m_pendingSceneName]();
    if (m_currentScene) {
        m_currentScene->init();
        std::cout << "[SceneManager] Escena cargada: " << m_pendingSceneName << "\n";
    }

    m_hasPendingChange = false;
    m_pendingSceneName.clear();
}

// Llamada por frame: aplica el cambio pendiente antes de actualizar la escena
// para evitar modificar la escena mientras está siendo usada.
void SceneManager::update(double dt) {
    if (m_hasPendingChange) {
        applyPendingSceneChange();
    }

    if (m_currentScene) {
        m_currentScene->update(dt);
    }
}

// Reenvía eventos de teclado a la escena actual. Mantener este método simple
// permite centralizar atajos globales si se desea en el futuro.
void SceneManager::keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {
    // Teclas globales de navegación entre prácticas
    //if (key == '0') {
    //    changeScene("Lab");
    //    return; // Consumimos el evento para que no interfiera con la escena
    //}
    //else if (key == '1') {
    //    changeScene("Escena P0");
    //    return; // Consumimos el evento para que no interfiera con la escena
    //}
    //else if (key == '2') {
    //    changeScene("Escena P02");
    //    return; // Consumimos el evento para que no interfiera con la escena
    //}
    //else if (key == '3') {
    //    changeScene("Escena P03");
    //    return; // Consumimos el evento para que no interfiera con la escena
    //}
    //else if (key == '4') {
    //    changeScene("Escena P1");
    //    return; // Consumimos el evento para que no interfiera con la escena
    //}
    //else if (key == '5') {
    //    changeScene("Escena P12");
    //    return; // Consumimos el evento para que no interfiera con la escena
    //}
    //else if (key == '6') {q
    //    changeScene("Escena P2");
    //    return; // Consumimos el evento para que no interfiera con la escena
    //}
    //else if (key == '7') {
    //    changeScene("Escena P3");
    //    return; // Consumimos el evento para que no interfiera con la escena
    //}
    //else if (key == '8') {
    //    changeScene("Escena P4");
    //    return; // Consumimos el evento para que no interfiera con la escena
    //}
    //else 
    //if (key == 'q') {
    //    changeScene("Escena P5");
    //    return; // Consumimos el evento para que no interfiera con la escena
    //}
    // Si no es una tecla de navegación global, se la pasamos a la escena activa
    if (m_currentScene != nullptr) {
        m_currentScene->keyPress(key, cameraTransform);
    }
}