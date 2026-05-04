#include "raylib.h"
#include "Vagon.h"
#include <string>
#include <cmath>
#include <list>

struct Ecuacion {
    int a = 0;
    int b = 0;
    char operacion = '+';
    int resultado = 0;
};

static void ReiniciarJuego(std::list<Vagon>& tren, Vector2& posTren, bool& gameOver, bool& mostrandoEcuacion, int& aciertos, bool& estacionActivada) {
    tren.clear();
    tren.push_back({ 0, true });
    AgregarVagonOrdenado(tren, GetRandomValue(10, 99));
    AgregarVagonOrdenado(tren, GetRandomValue(10, 99));

    posTren = { -400.0f, 0.0f };
    gameOver = false;
    mostrandoEcuacion = false;
    estacionActivada = false;
    aciertos = 0;
}

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Tren Radiactivo - Gino");

    // --- INICIALIZACIÓN DE AUDIO ---
    InitAudioDevice();

    Texture2D texLocomotora = LoadTexture("resource/locomotora.png");
    Texture2D texVagon = LoadTexture("resource/vagon.png");

    // Carga de Sonidos
    Music musicaFondo = LoadMusicStream("resource/fondo.mp3");
    Sound sndAcierto = LoadSound("resource/acierto.mp3");
    Sound sndError = LoadSound("resource/incorrecto.mp3");

    PlayMusicStream(musicaFondo);
    SetMusicVolume(musicaFondo, 0.4f);

    std::list<Vagon> tren;
    Vector2 posTren = { 0, 0 };
    bool gameOver = false, mostrandoEcuacion = false, estacionActivada = false;
    int aciertosTotales = 0;
    Ecuacion eqActual;

    ReiniciarJuego(tren, posTren, gameOver, mostrandoEcuacion, aciertosTotales, estacionActivada);

    float velocidadBase = 180.0f;
    std::string inputTexto = "";
    float temporizador = 7.0f;

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // Actualizar música
        UpdateMusicStream(musicaFondo);

        float dt = GetFrameTime();
        if (!gameOver) {
            if (!mostrandoEcuacion) {
                posTren.x += (velocidadBase + (float)(aciertosTotales * 5)) * dt;

                if (posTren.x > (float)screenWidth + 600.0f) {
                    posTren.x = -600.0f;
                    posTren.y += 100.0f;
                    estacionActivada = false;
                    if (posTren.y > 400.0f) posTren.y = 0.0f;
                }

                if (((posTren.x >= 105.0f && posTren.x <= 135.0f) || (posTren.x >= 505.0f && posTren.x <= 535.0f)) && !estacionActivada) {
                    mostrandoEcuacion = true;
                    estacionActivada = true;

                    int tipo = GetRandomValue(0, 2);
                    eqActual.a = GetRandomValue(10, 50);
                    eqActual.b = GetRandomValue(10, 40);
                    if (tipo == 0) { eqActual.operacion = '+'; eqActual.resultado = eqActual.a + eqActual.b; }
                    else if (tipo == 1) {
                        eqActual.operacion = '-';
                        if (eqActual.a < eqActual.b) { int t = eqActual.a; eqActual.a = eqActual.b; eqActual.b = t; }
                        eqActual.resultado = eqActual.a - eqActual.b;
                    }
                    else {
                        eqActual.operacion = 'x'; eqActual.a = GetRandomValue(2, 12); eqActual.b = GetRandomValue(2, 10);
                        eqActual.resultado = eqActual.a * eqActual.b;
                    }
                    temporizador = fmaxf(2.0f, 7.0f - ((float)aciertosTotales * 0.3f));
                    inputTexto = "";
                }

                if ((posTren.x > 150.0f && posTren.x < 490.0f) || posTren.x > 550.0f) estacionActivada = false;
            }
            else {
                temporizador -= dt;
                int key = GetCharPressed();
                while (key > 0) {
                    if (key >= '0' && key <= '9') inputTexto += (char)key;
                    key = GetCharPressed();
                }
                if (IsKeyPressed(KEY_BACKSPACE) && !inputTexto.empty()) inputTexto.pop_back();
                if (IsKeyPressed(KEY_ENTER) || temporizador <= 0) {
                    if (!inputTexto.empty() && std::stoi(inputTexto) == eqActual.resultado) {
                        PlaySound(sndAcierto); // Sonido Acierto
                        AgregarVagonOrdenado(tren, eqActual.resultado);
                        aciertosTotales++;
                        mostrandoEcuacion = false;
                    }
                    else {
                        PlaySound(sndError); // Sonido Error
                        DestruirVagon(tren);
                        if (tren.size() <= 1) gameOver = true;
                        mostrandoEcuacion = false;
                    }
                }
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (!gameOver) {
            for (int i = 0; i <= 4; i++) {
                float yBase = (float)i * 100.0f;
                float yRiel = yBase + 140.0f;
                float yVagonObjetivo = yBase + 105.0f;

                DrawLine(0, (int)yRiel, screenWidth, (int)yRiel, DARKGRAY);
                DrawTextureEx(texVagon, { 200.0f, yVagonObjetivo }, 0.0f, 0.5f, Fade(WHITE, 0.8f));
                DrawTextureEx(texVagon, { 600.0f, yVagonObjetivo }, 0.0f, 0.5f, Fade(WHITE, 0.8f));
            }

            DibujarTrenPro(tren, posTren, texLocomotora, texVagon);

            if (mostrandoEcuacion) {
                DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.4f));
                DrawRectangle(200, 200, 400, 160, RAYWHITE);
                DrawRectangleLines(200, 200, 400, 160, DARKGRAY);
                std::string textoEq = std::to_string(eqActual.a) + " " + eqActual.operacion + " " + std::to_string(eqActual.b) + " =";
                DrawText(textoEq.c_str(), 230, 240, 40, BLACK);
                DrawText(inputTexto.c_str(), 500, 240, 40, MAROON);
                DrawRectangle(220, 320, (int)(360.0f * (temporizador / 7.0f)), 10, RED);
            }
        }
        else {
            DrawRectangle(0, 0, screenWidth, screenHeight, BLACK);
            DrawText("GAME OVER", (screenWidth - MeasureText("GAME OVER", 60)) / 2, 220, 60, RED);
            Rectangle btnRestart = { (float)(screenWidth - 200) / 2.0f, 340.0f, 200.0f, 60.0f };
            if (CheckCollisionPointRec(GetMousePosition(), btnRestart)) {
                DrawRectangleRec(btnRestart, RED);
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) ReiniciarJuego(tren, posTren, gameOver, mostrandoEcuacion, aciertosTotales, estacionActivada);
            }
            else DrawRectangleRec(btnRestart, MAROON);
            DrawText("RESTART", (int)btnRestart.x + 45, (int)btnRestart.y + 15, 25, WHITE);
        }
        EndDrawing();
    }

    // --- DESCARGA Y CIERRE ---
    UnloadMusicStream(musicaFondo);
    UnloadSound(sndAcierto);
    UnloadSound(sndError);
    CloseAudioDevice();

    UnloadTexture(texLocomotora);
    UnloadTexture(texVagon);
    CloseWindow();
    return 0;
}