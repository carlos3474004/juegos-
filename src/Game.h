#pragma once

#include <string>
#include <vector>

enum class GameState {
    Menu,
    ColegioLetras,
    Baile,
    Canto,
    Viajes,
    Concierto
};

struct LetterChallenge {
    char letter;
    std::string word;
};

struct DanceNote {
    float x;
    float y;
    int direction;
    float speed;
    bool hit;
};

class AudioSystem {
public:
    AudioSystem();
    ~AudioSystem();

    void Initialize();
    void PlayTone(float frequency, float duration = 0.12f);
    void PlaySuccess();
    void PlayError();

private:
    bool initialized_ = false;
};

class Player {
public:
    std::string name = "Estrella";
    int score = 0;
    int stars = 0;
    std::string outfit = "Vestido Azul";
    std::vector<std::string> songsUnlocked = {"Aventura de la A", "Ritmo de la B"};
};

class Game {
public:
    Game();
    ~Game();

    int Run();

private:
    void Update();
    void Draw();

    void UpdateMenu();
    void UpdateColegioLetras();
    void UpdateBaile();
    void UpdateCanto();
    void UpdateViajes();
    void UpdateConcierto();

    void DrawMenu();
    void DrawColegioLetras();
    void DrawBaile();
    void DrawCanto();
    void DrawViajes();
    void DrawConcierto();

    void UpdateLetterChallenge();
    void SpawnDanceNote();
    void CheckDanceHit(int direction);
    void AdvanceState();

    GameState state_ = GameState::Menu;
    Player player_;
    AudioSystem audio_;

    std::vector<LetterChallenge> letters_;
    int currentLetterIndex_ = 0;
    float currentMessageTimer_ = 0.0f;
    std::string currentFeedback_ = "¡Vamos a aprender!";

    std::vector<DanceNote> danceNotes_;
    float danceSpawnTimer_ = 0.0f;

    int travelIndex_ = 0;
    float pitch_ = 0.0f;
    float songProgress_ = 0.0f;
    std::vector<std::string> cities_ = {"Playa", "Selva", "Teatro", "Ciudad"};
};
