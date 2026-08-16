#include "Game.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

#include "raylib.h"

namespace {
constexpr int kScreenWidth = 1280;
constexpr int kScreenHeight = 720;
constexpr float kDanceLaneWidth = 160.0f;
constexpr int kBaseScore = 100;

std::string LetterWord(char letter) {
    switch (letter) {
        case 'A': return "Avión";
        case 'B': return "Búho";
        case 'C': return "Cielo";
        case 'D': return "Delfín";
        case 'E': return "Estrella";
        case 'F': return "Flor";
        case 'G': return "Gato";
        case 'H': return "Helado";
        case 'I': return "Isla";
        case 'J': return "Juguete";
        case 'K': return "Koala";
        case 'L': return "Luna";
        case 'M': return "Mariposa";
        case 'N': return "Nube";
        case 'O': return "Oso";
        case 'P': return "Pato";
        case 'Q': return "Queso";
        case 'R': return "Rosa";
        case 'S': return "Sol";
        case 'T': return "Tigre";
        case 'U': return "Uvas";
        case 'V': return "Vaca";
        case 'W': return "Wafle";
        case 'X': return "Xilófono";
        case 'Y': return "Yoyo";
        case 'Z': return "Zorro";
        default: return "Mensaje";
    }
}

void DrawCenteredText(const std::string& text, int x, int y, int fontSize, Color color) {
    int textWidth = MeasureText(text.c_str(), fontSize);
    DrawText(text.c_str(), x - textWidth / 2, y, fontSize, color);
}
}  // namespace

AudioSystem::AudioSystem() = default;

AudioSystem::~AudioSystem() = default;

void AudioSystem::Initialize() {
    if (!initialized_) {
        InitAudioDevice();
        initialized_ = true;
    }
}

void AudioSystem::PlayTone(float frequency, float duration) {
    if (!initialized_) {
        return;
    }

    float sampleRate = 44100.0f;
    int sampleCount = static_cast<int>(sampleRate * duration);
    std::vector<short> sampleData(sampleCount);

    for (int i = 0; i < sampleCount; ++i) {
        float time = static_cast<float>(i) / sampleRate;
        float wave = sinf(2.0f * PI * frequency * time);
        sampleData[i] = static_cast<short>(wave * 20000.0f);
    }

    Wave waveData = {};
    waveData.frameCount = sampleCount;
    waveData.sampleRate = static_cast<int>(sampleRate);
    waveData.channels = 1;
    waveData.sampleSize = 16;
    waveData.data = sampleData.data();

    Sound tone = LoadSoundFromWave(waveData);
    PlaySound(tone);
    // Мы не освобождаем звук сразу, потому что синтезируется короткий тон.
    // В более продвинутом проекте лучше держать их в управляемом бассейне.
    UnloadSound(tone);
}

void AudioSystem::PlaySuccess() {
    PlayTone(660.0f, 0.18f);
    PlayTone(880.0f, 0.18f);
}

void AudioSystem::PlayError() {
    PlayTone(220.0f, 0.18f);
}

Game::Game() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(kScreenWidth, kScreenHeight, "Estrella del Abecedario: Aventura Musical");
    SetTargetFPS(60);
    audio_.Initialize();

    letters_.clear();
    for (char c = 'A'; c <= 'Z'; ++c) {
        letters_.push_back({c, LetterWord(c)});
    }

    UpdateLetterChallenge();
}

Game::~Game() {
    CloseAudioDevice();
    CloseWindow();
}

int Game::Run() {
    while (!WindowShouldClose()) {
        Update();
        Draw();
    }
    return 0;
}

void Game::Update() {
    switch (state_) {
        case GameState::Menu:
            UpdateMenu();
            break;
        case GameState::ColegioLetras:
            UpdateColegioLetras();
            break;
        case GameState::Baile:
            UpdateBaile();
            break;
        case GameState::Canto:
            UpdateCanto();
            break;
        case GameState::Viajes:
            UpdateViajes();
            break;
        case GameState::Concierto:
            UpdateConcierto();
            break;
    }
}

void Game::Draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    switch (state_) {
        case GameState::Menu:
            DrawMenu();
            break;
        case GameState::ColegioLetras:
            DrawColegioLetras();
            break;
        case GameState::Baile:
            DrawBaile();
            break;
        case GameState::Canto:
            DrawCanto();
            break;
        case GameState::Viajes:
            DrawViajes();
            break;
        case GameState::Concierto:
            DrawConcierto();
            break;
    }

    EndDrawing();
}

void Game::UpdateMenu() {
    if (IsKeyPressed(KEY_ONE)) state_ = GameState::ColegioLetras;
    if (IsKeyPressed(KEY_TWO)) state_ = GameState::Baile;
    if (IsKeyPressed(KEY_THREE)) state_ = GameState::Canto;
    if (IsKeyPressed(KEY_FOUR)) state_ = GameState::Viajes;
    if (IsKeyPressed(KEY_FIVE)) state_ = GameState::Concierto;
}

void Game::UpdateColegioLetras() {
    if (IsKeyPressed(KEY_ENTER)) {
        currentLetterIndex_ = (currentLetterIndex_ + 1) % static_cast<int>(letters_.size());
        UpdateLetterChallenge();
    }

    if (IsKeyPressed(KEY_SPACE)) {
        audio_.PlaySuccess();
        player_.score += 10;
        currentFeedback_ = "¡Excelente! La letra " + std::string(1, letters_[currentLetterIndex_].letter) + " suena genial.";
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        state_ = GameState::Menu;
    }

    if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_B) || IsKeyPressed(KEY_C) || IsKeyPressed(KEY_D) || IsKeyPressed(KEY_E) ||
        IsKeyPressed(KEY_F) || IsKeyPressed(KEY_G) || IsKeyPressed(KEY_H) || IsKeyPressed(KEY_I) || IsKeyPressed(KEY_J) ||
        IsKeyPressed(KEY_K) || IsKeyPressed(KEY_L) || IsKeyPressed(KEY_M) || IsKeyPressed(KEY_N) || IsKeyPressed(KEY_O) ||
        IsKeyPressed(KEY_P) || IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_R) || IsKeyPressed(KEY_S) || IsKeyPressed(KEY_T) ||
        IsKeyPressed(KEY_U) || IsKeyPressed(KEY_V) || IsKeyPressed(KEY_W) || IsKeyPressed(KEY_X) || IsKeyPressed(KEY_Y) ||
        IsKeyPressed(KEY_Z)) {
        int pressed = GetKeyPressed();
        char key = static_cast<char>(pressed);
        if (std::toupper(static_cast<unsigned char>(key)) == letters_[currentLetterIndex_].letter) {
            player_.score += 25;
            audio_.PlaySuccess();
            currentFeedback_ = "¡Acertaste! " + letters_[currentLetterIndex_].word + " empieza con " + letters_[currentLetterIndex_].letter;
            player_.stars += 1;
        } else {
            audio_.PlayError();
            currentFeedback_ = "Casi lo tienes. Intenta con la letra " + std::string(1, letters_[currentLetterIndex_].letter);
        }
    }
}

void Game::UpdateBaile() {
    danceSpawnTimer_ -= GetFrameTime();
    if (danceSpawnTimer_ <= 0.0f) {
        SpawnDanceNote();
        danceSpawnTimer_ = 1.4f;
    }

    for (auto& note : danceNotes_) {
        note.y += note.speed * GetFrameTime() * 90.0f;
        if (note.y > kScreenHeight - 120.0f && !note.hit) {
            note.hit = true;
            audio_.PlayError();
            player_.score = std::max(0, player_.score - 5);
        }
    }

    if (IsKeyPressed(KEY_LEFT)) CheckDanceHit(0);
    if (IsKeyPressed(KEY_RIGHT)) CheckDanceHit(1);
    if (IsKeyPressed(KEY_UP)) CheckDanceHit(2);
    if (IsKeyPressed(KEY_DOWN)) CheckDanceHit(3);

    if (IsKeyPressed(KEY_ESCAPE)) state_ = GameState::Menu;
    if (IsKeyPressed(KEY_ENTER)) state_ = GameState::Canto;

    danceNotes_.erase(std::remove_if(danceNotes_.begin(), danceNotes_.end(), [](const DanceNote& note) {
        return note.y > kScreenHeight + 40.0f;
    }), danceNotes_.end());
}

void Game::UpdateCanto() {
    if (IsKeyPressed(KEY_SPACE)) {
        player_.score += 15;
        audio_.PlaySuccess();
        currentFeedback_ = "¡Muy bien! Estás cantando con ritmo.";
    }
    if (IsKeyPressed(KEY_ESCAPE)) state_ = GameState::Menu;
    if (IsKeyPressed(KEY_ENTER)) state_ = GameState::Viajes;
    songProgress_ += GetFrameTime() * 18.0f;
    pitch_ = 440.0f + 40.0f * sinf(songProgress_ * 0.8f);
}

void Game::UpdateViajes() {
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
        travelIndex_ = (travelIndex_ + 1) % static_cast<int>(cities_.size());
    }
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
        travelIndex_ = (travelIndex_ + static_cast<int>(cities_.size()) - 1) % static_cast<int>(cities_.size());
    }
    if (IsKeyPressed(KEY_ENTER)) {
        state_ = GameState::Concierto;
        player_.score += 30;
    }
    if (IsKeyPressed(KEY_ESCAPE)) state_ = GameState::Menu;
}

void Game::UpdateConcierto() {
    if (IsKeyPressed(KEY_SPACE)) {
        player_.score += 30;
        audio_.PlaySuccess();
        currentFeedback_ = "¡El público canta contigo!";
    }
    if (IsKeyPressed(KEY_ENTER)) {
        state_ = GameState::Menu;
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        state_ = GameState::Menu;
    }
}

void Game::DrawMenu() {
    DrawRectangle(0, 0, kScreenWidth, kScreenHeight, {255, 204, 229, 255});
    DrawCircle(kScreenWidth / 2, 160, 120, {255, 223, 128, 255});
    DrawCenteredText("Estrella del Abecedario", kScreenWidth / 2, 110, 44, DARKBLUE);
    DrawCenteredText("Aventura Musical", kScreenWidth / 2, 170, 30, ORANGE);

    DrawRectangle(140, 260, 1000, 300, {255, 255, 255, 220});
    DrawCenteredText("1. Colegio Letras", kScreenWidth / 2, 310, 30, DARKBLUE);
    DrawCenteredText("2. Competencia de Baile", kScreenWidth / 2, 360, 30, DARKBLUE);
    DrawCenteredText("3. Competencia de Canto", kScreenWidth / 2, 410, 30, DARKBLUE);
    DrawCenteredText("4. Mapa de Viajes", kScreenWidth / 2, 460, 30, DARKBLUE);
    DrawCenteredText("5. Gran Concierto", kScreenWidth / 2, 510, 30, DARKBLUE);

    DrawCenteredText("Puntaje: " + std::to_string(player_.score), kScreenWidth / 2, 620, 26, DARKPURPLE);
}

void Game::DrawColegioLetras() {
    DrawRectangle(0, 0, kScreenWidth, kScreenHeight, {173, 216, 230, 255});
    DrawRectangle(60, 60, 1160, 600, {255, 255, 255, 220});
    DrawCenteredText("Aula de Letras", kScreenWidth / 2, 90, 38, DARKBLUE);
    DrawCenteredText("Letra actual", kScreenWidth / 2, 170, 26, DARKBLUE);

    const auto& current = letters_[currentLetterIndex_];
    DrawText(TextFormat("%c", current.letter), kScreenWidth / 2 - 50, 220, 150, {255, 153, 51, 255});
    DrawCenteredText("Palabra: " + current.word, kScreenWidth / 2, 400, 36, DARKPURPLE);
    DrawCenteredText("Presiona la letra correcta en el teclado", kScreenWidth / 2, 470, 24, DARKGRAY);
    DrawCenteredText(currentFeedback_, kScreenWidth / 2, 520, 24, MAROON);
    DrawCenteredText("Puntaje: " + std::to_string(player_.score) + "  Estrellas: " + std::to_string(player_.stars), kScreenWidth / 2, 575, 24, DARKBLUE);

    DrawCenteredText("ESC: Menu   ENTER: Siguiente letra   ESPACIO: Sonido", kScreenWidth / 2, 635, 20, DARKGRAY);
}

void Game::DrawBaile() {
    DrawRectangle(0, 0, kScreenWidth, kScreenHeight, {147, 112, 219, 255});

    for (int i = 0; i < 4; ++i) {
        DrawRectangle(210 + i * 200, 70, 150, 560, {255, 255, 255, 160});
    }

    DrawCenteredText("Competencia de Baile", kScreenWidth / 2, 30, 36, WHITE);
    DrawCenteredText("Puntaje: " + std::to_string(player_.score), kScreenWidth / 2, 650, 22, WHITE);

    for (const auto& note : danceNotes_) {
        int laneX = 210 + note.direction * 200;
        DrawRectangle(laneX + 25, static_cast<int>(note.y), 100, 40, ORANGE);
        DrawText(TextFormat("%d", note.direction + 1), laneX + 58, static_cast<int>(note.y) + 8, 24, WHITE);
    }

    DrawRectangle(210, 610, 760, 20, {255, 255, 255, 200});
    DrawCenteredText("Flechas: <- -> ^ v  ESC: Menu  ENTER: Canto", kScreenWidth / 2, 668, 18, WHITE);
}

void Game::DrawCanto() {
    DrawRectangle(0, 0, kScreenWidth, kScreenHeight, {255, 218, 185, 255});
    DrawCenteredText("Competencia de Canto", kScreenWidth / 2, 60, 38, DARKBLUE);
    DrawRectangle(100, 140, 1080, 430, {255, 255, 255, 200});
    DrawCenteredText("La luna brilla y el sol te acompaña", kScreenWidth / 2, 250, 34, DARKBLUE);
    DrawCenteredText("Acompaña la melodía con tu voz o con el teclado", kScreenWidth / 2, 340, 24, DARKBLUE);
    DrawCenteredText(currentFeedback_, kScreenWidth / 2, 410, 24, MAROON);
    DrawCenteredText("Puntaje: " + std::to_string(player_.score), kScreenWidth / 2, 560, 28, DARKBLUE);
    DrawCenteredText("ESPACIO: cantar  ENTER: Viajes  ESC: Menu", kScreenWidth / 2, 610, 20, DARKGRAY);
}

void Game::DrawViajes() {
    DrawRectangle(0, 0, kScreenWidth, kScreenHeight, {173, 255, 183, 255});
    DrawCenteredText("Mapa de Viajes", kScreenWidth / 2, 60, 38, DARKGREEN);
    DrawRectangle(150, 160, 980, 420, {255, 255, 255, 200});

    std::vector<Vector2> route = {
        {250, 500}, {470, 330}, {700, 440}, {980, 300}
    };

    for (size_t i = 0; i < route.size(); ++i) {
        DrawCircleV(route[i], 26, static_cast<int>(i) == travelIndex_ ? GOLD : GRAY);
        DrawCenteredText(cities_[i], static_cast<int>(route[i].x), static_cast<int>(route[i].y) - 40, 22, DARKBLUE);
    }

    DrawCenteredText("Destino actual: " + cities_[travelIndex_], kScreenWidth / 2, 620, 26, DARKGREEN);
    DrawCenteredText("← → Cambiar   ENTER: Concierto   ESC: Menu", kScreenWidth / 2, 670, 18, DARKGRAY);
}

void Game::DrawConcierto() {
    DrawRectangle(0, 0, kScreenWidth, kScreenHeight, {25, 25, 70, 255});
    DrawRectangle(80, 120, 1120, 500, {255, 255, 255, 30});
    DrawCenteredText("Gran Concierto en Vivo", kScreenWidth / 2, 80, 40, {255, 255, 102, 255});

    DrawCircle(kScreenWidth / 2, 230, 120, {255, 204, 0, 180});
    DrawRectangle(210, 380, 860, 180, {255, 255, 255, 60});
    DrawCenteredText("Escenario brillante con público animando", kScreenWidth / 2, 430, 32, WHITE);
    DrawCenteredText("Vestuario: " + player_.outfit, kScreenWidth / 2, 500, 24, WHITE);
    DrawCenteredText(currentFeedback_, kScreenWidth / 2, 560, 24, {255, 214, 102, 255});
    DrawCenteredText("ESPACIO: cantar   ENTER: volver al menú", kScreenWidth / 2, 650, 20, WHITE);
}

void Game::UpdateLetterChallenge() {
    currentLetterIndex_ = std::min(currentLetterIndex_, static_cast<int>(letters_.size() - 1));
    currentFeedback_ = "Busca la letra " + std::string(1, letters_[currentLetterIndex_].letter) + " y escucha su sonido.";
}

void Game::SpawnDanceNote() {
    DanceNote note;
    note.direction = GetRandomValue(0, 3);
    note.x = 210.0f + note.direction * 200.0f;
    note.y = -20.0f;
    note.speed = GetRandomValue(50, 90) / 10.0f;
    note.hit = false;
    danceNotes_.push_back(note);
}

void Game::CheckDanceHit(int direction) {
    for (auto& note : danceNotes_) {
        if (note.direction == direction && !note.hit && note.y >= 500.0f && note.y <= 620.0f) {
            note.hit = true;
            player_.score += 15;
            audio_.PlaySuccess();
            currentFeedback_ = "¡Ritmo perfecto!";
            return;
        }
    }
    audio_.PlayError();
    currentFeedback_ = "Sigue intentando, el pulso está cerca.";
}

void Game::AdvanceState() {
    int current = static_cast<int>(state_);
    state_ = static_cast<GameState>((current + 1) % 6);
}
