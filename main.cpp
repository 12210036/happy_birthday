#include "raylib.h"
#include <string>
#include <vector>
#include <iostream>

int main(){
    std::string nombre;
    std::cout << "nombre: ";
    std::getline(std::cin, nombre);

    const int screenWidth = 800;
    const int screenHeight = 450;

    std::vector<int> numeros_random_x;
    std::vector<int> numeros_random_y;

    InitWindow(screenWidth, screenHeight, "happy birthday");

    // --- INICIALIZAR EL SISTEMA DE AUDIO ---
    InitAudioDevice();

    // Cargar tu archivo de sonido (puedes usar .wav, .mp3 o .ogg)
    Sound sonidoSoplo = LoadSound("./audio/apaga-la-vela.mp3");

    std::vector<Texture2D> imagenes;
    Texture2D pastel = LoadTexture("./img/pastel.png");

    // Cargar texturas
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/Pancakes_Cream.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/BerryWaffles.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/CherryChocolatePot.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/Pancakes.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/Pancakes_Banoffee.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/Pancakes_Rainbow.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/PannaCotta.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/PinkJelly.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/RedJelly.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/RedVelvetCake.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/PoachedPear.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/SwissRoll.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/Waffles.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/VanillaCake.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/Tirimasu.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/FunfettiDonut.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/CremeCaramel.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/CookieCheesecake.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/BakewellTart.png"));
    imagenes.push_back(LoadTexture("./img/Dessert_Icons/Profiteroles.png"));

    float nuevoAncho = 60.0f;
    float nuevoAlto = 60.0f;

    bool presionado;

    float anchoPastel = 360.0f;
    float altoPastel = 360.0f;

    Rectangle sourcePastel = { 0.0f, 0.0f, (float)pastel.width, (float)pastel.height };
    Rectangle destPastel = {
        (screenWidth - anchoPastel) / 2.0f,
        (screenHeight - altoPastel) / 2.0f,
        anchoPastel,
        altoPastel
    };

    std::vector<Rectangle> sourceRec;

    for (size_t i = 0; i < imagenes.size(); i++) {
        sourceRec.push_back({ 0.0f, 0.0f, (float)imagenes[i].width, (float)imagenes[i].height });
        numeros_random_x.push_back(GetRandomValue(0, screenWidth - (int)nuevoAncho));
        numeros_random_y.push_back(GetRandomValue(0, screenHeight - (int)nuevoAlto));
    }

    std::string mensajeCumple = "Happy Birthday " + nombre + "!S";

    // --- CONFIGURACIÓN DEL BOTÓN ---
    Rectangle botonVela = { screenWidth/2.0 - 85, screenHeight - 10, 170, 40 };

    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        // --- LÓGICA DEL BOTÓN Y AUDIO ---
        Vector2 mousePos = GetMousePosition();
        bool sobreBoton = CheckCollisionPointRec(mousePos, botonVela);

        // Al hacer clic, reproducimos el sonido
        if (sobreBoton && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            PlaySound(sonidoSoplo);
            presionado = true;
        }

        std::vector<Rectangle> destRec;
        for (size_t i = 0; i < imagenes.size(); i++) {
            destRec.push_back({
                (float)numeros_random_x[i],
                (float)numeros_random_y[i],
                nuevoAncho,
                nuevoAlto
            });
        }

        Vector2 origin = { 0.0f, 0.0f };

        Vector2 luzArribaIzquierda = { screenWidth / 2.0f - 45.0f, 0.0f };
        Vector2 luzArribaDerecha   = { screenWidth / 2.0f + 45.0f, 0.0f };
        Vector2 luzAbajoIzquierda  = { screenWidth / 2.0f - 200.0f, screenHeight / 2.0f + 160.0f };
        Vector2 luzAbajoDerecha    = { screenWidth / 2.0f + 200.0f, screenHeight / 2.0f + 160.0f };

        BeginDrawing();

            ClearBackground(RAYWHITE);

            // 1. Dibujar postres de fondo
            for (size_t i = 0; i < imagenes.size(); i++) {
                DrawTexturePro(imagenes[i], sourceRec[i], destRec[i], origin, 0.0f, Fade(WHITE, 0.8f));
            }

            // 2. EFECTOS DE LUZ (Permanecen intactos)
            DrawRectangle(0, 0, screenWidth + 100, screenHeight + 100, Fade(BLACK, 0.65f));

            Color colorRayo = Fade(YELLOW, 0.25f);
            DrawTriangle(luzArribaIzquierda, luzAbajoIzquierda, luzAbajoDerecha, colorRayo);
            DrawTriangle(luzArribaIzquierda, luzAbajoDerecha, luzArribaDerecha, colorRayo);

            DrawEllipse(screenWidth / 2.0f, 0, 45, 12, Fade(WHITE, 0.9f));

            // 3. Pastel centrado
            DrawTexturePro(pastel, sourcePastel, destPastel, origin, 0.0f, WHITE);

            // 4. Texto
            int tamanoFuente = 24;
            int anchoTexto = MeasureText(mensajeCumple.c_str(), tamanoFuente);
            DrawText(mensajeCumple.c_str(), (screenWidth - anchoTexto) / 2, screenHeight - 50, tamanoFuente, RAYWHITE);

            // 5. DIBUJAR EL BOTÓN RECTANGULAR
            Color colorBoton = sobreBoton ? LIGHTGRAY : GRAY;
            DrawRectangleRec(botonVela, colorBoton);
            DrawRectangleLinesEx(botonVela, 2, DARKGRAY);

            DrawText("Apaga la vela", (int)botonVela.x + 15, (int)botonVela.y + 12, 18, BLACK);



        EndDrawing();
    }

    // --- LIBERAR RECURSOS ---
    UnloadSound(sonidoSoplo);  // Descargar el sonido de la memoria RAM
    CloseAudioDevice();        // Cerrar el dispositivo de audio

    for (size_t i = 0; i < imagenes.size(); i++) {
        UnloadTexture(imagenes[i]);
    }
    UnloadTexture(pastel);

    CloseWindow();

    return 0;
}
