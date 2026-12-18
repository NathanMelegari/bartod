# Bartod

Bartod is a lightweight 2D game engine written in C++, built on SDL3 and OpenGL ES 3.

## Architecture

The engine follows a hierarchical structure:

Game
 └── Scene
      └── Entity

- Game: Manages the application lifecycle and active scenes.
- Scene: Manages entities and handles input, updates and rendering.
- Entity: Represents an object within a scene.

## Getting Started

Clone the repository:
```bash
git clone https://github.com/NathanMelegari/bartod
cd bartod
```
Build the project:
```bash
cmake -S . -B build
cmake --build build
```
Usage Example
```cpp
#include "bartod/bartod.hpp"
#include <memory>

class Player : public btd::core::Entity {
public:
    Player() : Entity(1) {
        texture_ = btd::graphic::createTexture("player.png");
    }
};

class Gameplay : public btd::core::Scene {
public:
    Gameplay() : Scene("Gameplay") {
        addEntity(std::make_unique<Player>());
    }

    void input(btd::io::InputManager& input) override {
        auto player = getEntity(1);

        if (input.keyboard.isKeyDown(btd::io::Key::W)) {
            player->setPosition(
                player->position().x,
                player->position().y + 10
            );
        }
    }

    void update(float deltaTime) override {
        for (const auto& entity : entities_) {
            entity->update(deltaTime);
        }
    }

    void render(btd::graphic::Renderer& renderer) override {
        for (const auto& entity : entities_) {
            renderer.draw(entity->texture(), 32, 32);
        }
    }
};

int main() {
    auto app = std::make_unique<btd::core::Game>(
        "Bartod Game", 800, 600
    );

    app->addScene(std::make_unique<Gameplay>());
    app->setCurrentScene("Gameplay");
    app->run();

    return 0;
}
```
## Documentation

See ""docs/api.md"" (docs/api.md) for API documentation, including classes, methods and usage details.

## License

This project is licensed under the MIT License. See "LICENSE" (LICENSE) for details.
