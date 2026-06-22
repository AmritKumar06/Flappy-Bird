#pragma once
// Prevents this header file from being included multiple times

#include <SFML/Graphics.hpp>

// Bird class handles player movement and rendering
class Bird
{
public:

    // Sprite used to display the bird
    sf::Sprite sprite;

    // Current vertical velocity
    float velocityY;

    // Gravity pulling the bird downward
    float gravity;

    // Upward force applied when flapping
    float flapStrength;

    // Fixed render size for the bird
    static const float RENDER_W;
    static const float RENDER_H;

    // Constructor initializes bird properties
    Bird(sf::Texture &texture, float startX, float startY)
    {
        velocityY = 0.f;

        // Physics values
        gravity = 1000.f;
        flapStrength = -380.f;

        // Apply texture to sprite
        sprite.setTexture(texture);

        // Get original texture size
        sf::Vector2u texSize = texture.getSize();

        // Calculate scaling factors
        float scaleX = RENDER_W / (float)texSize.x;
        float scaleY = RENDER_H / (float)texSize.y;

        // Resize bird sprite
        sprite.setScale(scaleX, scaleY);

        // Set origin to center for smooth rotation
        sprite.setOrigin(
            (float)texSize.x / 2.f,
            (float)texSize.y / 2.f
        );

        // Set initial bird position
        sprite.setPosition(startX, startY);
    }

    // Makes the bird jump upward
    void flap()
    {
        velocityY = flapStrength;
    }

    // Updates bird movement and rotation
    void update(float dt)
    {
        // Apply gravity
        velocityY += gravity * dt;

        // Move bird vertically
        sprite.move(0.f, velocityY * dt);

        // Rotate bird based on movement speed
        float angle = velocityY * 0.06f;

        // Limit rotation angle
        if (angle > 75.f)
            angle = 75.f;

        if (angle < -25.f)
            angle = -25.f;

        sprite.setRotation(angle);
    }

    // Returns collision bounds for the bird
    sf::FloatRect getBounds() const
    {
        sf::FloatRect b = sprite.getGlobalBounds();

        // Reduce hitbox slightly for fair collision
        float sx = b.width * 0.15f;
        float sy = b.height * 0.15f;

        return sf::FloatRect(
            b.left + sx,
            b.top + sy,
            b.width - sx * 2.f,
            b.height - sy * 2.f
        );
    }

    // Draw bird on the screen
    void draw(sf::RenderWindow &window)
    {
        window.draw(sprite);
    }

    // Reset bird position and movement
    void reset(float x, float y)
    {
        sprite.setPosition(x, y);

        sprite.setRotation(0.f);

        velocityY = 0.f;
    }
};

// Fixed bird rendering dimensions
const float Bird::RENDER_W = 50.f;
const float Bird::RENDER_H = 40.f;