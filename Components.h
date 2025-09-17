#ifndef COMPONENTS_H
#define COMPONENTS_H

#include <SFML/Graphics.hpp>
#include <string>

// Simple component structs. In a full ECS, these would be more formal.
struct TransformComponent {
    sf::Vector2f position;
    sf::Vector2f scale;
    float rotation = 0.0f;
};

struct SpriteComponent {
    sf::RectangleShape shape;
};

struct MovementComponent {
    sf::Vector2f velocity = {0.0f, 0.0f};
    float speed = 0.0f;
    float jumpForce = 0.0f;
};

// A simple entity for this demo
struct Entity {
    TransformComponent transform;
    SpriteComponent sprite;
    MovementComponent movement;
    std::string tag;
};

#endif // COMPONENTS_H
