#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <cmath>

// Pipe class handles obstacle generation and movement
class Pipe{

public:

    // Top and bottom pipe shapes
    sf::RectangleShape topRect;
    sf::RectangleShape botRect;

    // Pipe position and movement values
    float x;
    float gapY;
    float gapSize;
    float speed;

    // Prevents scoring multiple times
    bool scored;

    // Oscillation settings for hard mode
    bool oscillate;
    float oscillateTimer;
    float oscillateAmp;
    float oscillateSpeed;

    // Fixed pipe width
    static const float PIPE_W;

    // Constructor initializes pipe properties
    Pipe(sf::Texture &pipeTexture,
         float startX,
         float playAreaH,
         float gap,
         float scrollSpeed,
         bool hardMode = false)
    {
        x = startX;

        gapSize = gap;
        speed = scrollSpeed;

        scored = false;

        // Enable moving pipes in hard mode
        oscillate = hardMode;

        oscillateTimer = 0.f;
        oscillateAmp = 55.f;
        oscillateSpeed = 2.0f;

        // Generate random gap position
        float margin = gapSize / 2.f + 70.f;

        float range = playAreaH - margin * 2.f;

        if (range < 1.f)
            range = 1.f;

        gapY = margin +
               (float)(std::rand() % (int)range);

        // Apply texture to pipes
        topRect.setTexture(&pipeTexture);
        botRect.setTexture(&pipeTexture);

        updateRects(playAreaH);
    }

    // Updates pipe sizes and positions
    void updateRects(float playAreaH)
    {
        float gapTop = gapY - gapSize / 2.f;

        float gapBottom = gapY + gapSize / 2.f;

        // Top pipe
        float topH = gapTop;

        if (topH < 0.f)
            topH = 0.f;

        topRect.setSize(
            sf::Vector2f(PIPE_W, topH)
        );

        topRect.setPosition(
            x - PIPE_W / 2.f,
            0.f
        );

        topRect.setTextureRect(
            sf::IntRect(
                0, 0,
                (int)PIPE_W,
                (int)topH
            )
        );

        // Bottom pipe
        float botH = playAreaH - gapBottom;

        if (botH < 0.f)
            botH = 0.f;

        botRect.setSize(
            sf::Vector2f(PIPE_W, botH)
        );

        botRect.setPosition(
            x - PIPE_W / 2.f,
            gapBottom
        );

        botRect.setTextureRect(
            sf::IntRect(
                0,
                (int)botH,
                (int)PIPE_W,
                -(int)botH
            )
        );
    }

    // Updates pipe movement
    void update(float dt, float playAreaH)
    {
        // Move pipe left
        x -= speed * dt;

        // Oscillating movement in hard mode
        if (oscillate)
        {
            oscillateTimer += dt;

            float delta =
                oscillateAmp *
                std::sin(
                    oscillateSpeed *
                    oscillateTimer
                ) * dt;

            gapY += delta;

            // Keep gap inside screen
            float margin = gapSize / 2.f + 70.f;

            if (gapY < margin)
                gapY = margin;

            if (gapY > playAreaH - margin)
                gapY = playAreaH - margin;
        }

        updateRects(playAreaH);
    }

    // Checks if pipe moved outside screen
    bool isOffScreen() const
    {
        return (x + PIPE_W / 2.f) < 0.f;
    }

    // Returns true when bird passes pipe
    bool checkScore(float birdX)
    {
        if (!scored && birdX > x)
        {
            scored = true;
            return true;
        }

        return false;
    }

    // Collision detection with bird
    bool collides(sf::FloatRect birdBounds) const
    {
        return
            birdBounds.intersects(
                topRect.getGlobalBounds()
            ) ||

            birdBounds.intersects(
                botRect.getGlobalBounds()
            );
    }

    // Draw pipes on screen
    void draw(sf::RenderWindow &window)
    {
        window.draw(topRect);
        window.draw(botRect);
    }
};

// Pipe width constant
const float Pipe::PIPE_W = 70.f;