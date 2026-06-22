#include <SFML/Graphics.hpp>   // Graphics library
#include <SFML/Audio.hpp>     // Audio library
#include <iostream>
#include <fstream>            // File handling for high score
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include "Bird.h"
#include "Pipe.h"

// Window and gameplay constants
const int WIN_W = 900;
const int WIN_H = 600;
const float GROUND_H = 60.f;
const float PIPE_SPAWN_X = WIN_W + 50.f;
const float PIPE_INTERVAL = 2.2f;

// Stores settings for each difficulty mode
struct DifficultySettings{
    std::string name;
    float gapSize;
    float pipeSpeed;
    bool oscillate;
};

// Difficulty presets
const DifficultySettings DIFFICULTIES[3] = {
    {"EASY", 210.f, 180.f, false},
    {"MEDIUM", 170.f, 230.f, false},
    {"HARD", 140.f, 270.f, true}
};

// Different game states
enum class GameState{
    MENU,
    PLAYING,
    PAUSED,
    GAMEOVER
};

// Load saved high score from file
int loadHighScore(){
    std::ifstream f("highscore.txt");

    int hs = 0;

    if (f.is_open())
        f >> hs;

    return hs;
}

// Save new high score to file
void saveHighScore(int hs){
    std::ofstream f("highscore.txt");

    if (f.is_open())
        f << hs;
}

int main(){

    // Initialize random seed
    std::srand((unsigned)std::time(nullptr));

    // Create game window
    sf::RenderWindow window(
        sf::VideoMode(WIN_W, WIN_H),
        "Flappy!!!"
    );

    window.setFramerateLimit(60);

    // Load font
    sf::Font font;

    if (!font.loadFromFile("Assets/arial.ttf")){
        std::cerr << "Warning: Could not load font\n";
    }

    // Load textures
    sf::Texture birdTex, pipeTex;

    if (!birdTex.loadFromFile("Assets/Bird.png"))
        std::cerr << "Warning: Could not load bird image\n";

    if (!pipeTex.loadFromFile("Assets/Pipes.png"))
        std::cerr << "Warning: Could not load pipe image\n";

    pipeTex.setRepeated(true);

    // Create ground rectangle
    sf::RectangleShape ground(
        sf::Vector2f((float)WIN_W, GROUND_H)
    );

    ground.setFillColor(sf::Color(210, 180, 100));
    ground.setPosition(0.f, WIN_H - GROUND_H);

    // Load sound effects
    sf::SoundBuffer flapBuf, hitBuf, scoreBuf;
    sf::Sound flapSound, hitSound, scoreSound;

    flapBuf.loadFromFile("Assets/flap.wav");
    hitBuf.loadFromFile("Assets/hit.wav");
    scoreBuf.loadFromFile("Assets/score.wav");

    flapSound.setBuffer(flapBuf);
    hitSound.setBuffer(hitBuf);
    scoreSound.setBuffer(scoreBuf);

    // Background music
    sf::Music bgMusic;

    if (bgMusic.openFromFile("Assets/bgmusic.ogg")){
        bgMusic.setLoop(true);
        bgMusic.setVolume(40.f);
        bgMusic.play();
    }

    // Initial game setup
    GameState state = GameState::MENU;
    int diffIndex = 0;

    int score = 0;
    int highScore = loadHighScore();

    // Create bird object
    Bird bird(birdTex, WIN_W * 0.25f, WIN_H / 2.f);

    // Store all pipes
    std::vector<Pipe> pipes;

    float pipeTimer = 0.f;

    sf::Clock clock;

    // Helper function for creating text
    auto makeText =
    [&](const std::string &str,
        unsigned size,
        sf::Color col,
        float x,
        float y) -> sf::Text
    {
        sf::Text t(str, font, size);

        t.setFillColor(col);
        t.setOutlineColor(sf::Color::Black);
        t.setOutlineThickness(2.f);

        sf::FloatRect r = t.getLocalBounds();

        // Center text origin
        t.setOrigin(r.width / 2.f, r.height / 2.f);

        t.setPosition(x, y);

        return t;
    };

    // Reset game values
    auto resetGame = [&]()
    {
        bird.reset(WIN_W * 0.25f, WIN_H / 2.f);

        pipes.clear();

        pipeTimer = 0.f;
        score = 0;

        state = GameState::PLAYING;

        clock.restart();
    };

    // Main game loop
    while (window.isOpen()){

        // Delta time calculation
        float dt = clock.restart().asSeconds();

        // Prevent sudden lag spikes
        if (dt > 0.05f)
            dt = 0.05f;

        sf::Event event;

        // Handle events
        while (window.pollEvent(event)){

            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed){

                // Menu controls
                if (state == GameState::MENU){

                    if (event.key.code == sf::Keyboard::Num1){
                        diffIndex = 0;
                        resetGame();
                    }

                    if (event.key.code == sf::Keyboard::Num2){
                        diffIndex = 1;
                        resetGame();
                    }

                    if (event.key.code == sf::Keyboard::Num3){
                        diffIndex = 2;
                        resetGame();
                    }
                }

                // Gameplay controls
                if (state == GameState::PLAYING){

                    // Bird jump
                    if (event.key.code == sf::Keyboard::Space){
                        bird.flap();
                        flapSound.play();
                    }

                    // Pause game
                    if (event.key.code == sf::Keyboard::P ||
                        event.key.code == sf::Keyboard::Escape){

                        state = GameState::PAUSED;
                        clock.restart();
                    }
                }

                // Resume game
                if (state == GameState::PAUSED){

                    if (event.key.code == sf::Keyboard::P ||
                        event.key.code == sf::Keyboard::Escape ||
                        event.key.code == sf::Keyboard::Space){

                        state = GameState::PLAYING;
                    }
                }

                // Game over controls
                if (state == GameState::GAMEOVER){

                    if (event.key.code == sf::Keyboard::Space)
                        resetGame();

                    if (event.key.code == sf::Keyboard::M)
                        state = GameState::MENU;
                }
            }
        }

        // Update gameplay
        if (state == GameState::PLAYING){

            const DifficultySettings &diff =
                DIFFICULTIES[diffIndex];

            // Update bird physics
            bird.update(dt);

            // Spawn pipes
            pipeTimer += dt;

            if (pipeTimer >= PIPE_INTERVAL){

                pipeTimer = 0.f;

                pipes.emplace_back(
                    pipeTex,
                    PIPE_SPAWN_X,
                    (float)(WIN_H - GROUND_H),
                    diff.gapSize,
                    diff.pipeSpeed,
                    diff.oscillate
                );
            }

            // Update all pipes
            for (auto &p : pipes)
                p.update(dt, (float)(WIN_H - GROUND_H));

            // Remove off-screen pipes
            pipes.erase(
                std::remove_if(
                    pipes.begin(),
                    pipes.end(),
                    [](const Pipe &p){
                        return p.isOffScreen();
                    }),
                pipes.end()
            );

            // Score checking
            for (auto &p : pipes){

                if (p.checkScore(
                    bird.sprite.getPosition().x)){

                    score++;
                    scoreSound.play();

                    // Update high score
                    if (score > highScore){

                        highScore = score;

                        saveHighScore(highScore);
                    }
                }
            }

            // Collision detection
            bool hit = false;

            for (auto &p : pipes){

                if (p.collides(bird.getBounds())){
                    hit = true;
                    break;
                }
            }

            // Check screen boundaries
            float birdTop = bird.getBounds().top;

            float birdBottom =
                bird.getBounds().top +
                bird.getBounds().height;

            if (birdBottom >= WIN_H - GROUND_H ||
                birdTop <= 0.f)
                hit = true;

            // End game on collision
            if (hit){

                hitSound.play();

                state = GameState::GAMEOVER;
            }
        }

        // Clear screen
        window.clear(sf::Color(113, 197, 207));

        // Draw ground
        window.draw(ground);

        // Draw menu screen
        if (state == GameState::MENU){

            window.draw(makeText(
                "FLAPPY BIRD",
                54,
                sf::Color::Yellow,
                WIN_W / 2.f,
                WIN_H * 0.22f
            ));
        }
    }

    return 0;
}