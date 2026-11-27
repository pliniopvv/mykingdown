#define SOL_NO_LUA_HPP 1
#define SOL_ALL_SAFETIES_ON 1
#define SOL_CHECK_ARGUMENTS 1

#define SOL_LUA_VERSION 504

#include <iostream>
#include <vector>
#include <sol/sol.hpp>
#include <cassert>

#include "raylib.h"
#include "types.hpp"

#include "include/perlin_noise.h"

Map generate_terrain();
TextMap load_assets();
void draw_terrain(Map &mapa, TextMap &texturas);

struct WorldObject {
    int id;
    std::string sprite;
};

struct Player {
    Vector2 pos = {0.0f, 0.0f};
    Texture2D *sprite = nullptr;
};

std::vector<WorldObject> read_items_lua();

const int MAX_MAP_WIDTH = 512;
const int MAX_MAP_HEIGHT = 512;

int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "My KingDown");

    // geração do mapa
    Map mapa = generate_terrain();
    // carregament de texturas básicas;
    TextMap texturas = load_assets();
    // carregamento de itens;
    std::vector<WorldObject> world_items = read_items_lua();
    
    // configure player
    Player player;
    player.sprite = &texturas['p'];
    player.pos.x = screenWidth/2 - player.sprite->width/2;
    player.pos.y = screenHeight/2 - player.sprite->height/2;

    // Camera2D
    Camera2D camera = { 0 };
    camera.target = (Vector2){player.pos.x + 20.0f, player.pos.y + 20.0f};
    camera.offset = (Vector2){ GetRenderWidth()/2.0f , GetRenderHeight()/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    SetTargetFPS(60);

    // Main game loop
    while (!WindowShouldClose())
    {

        //                                                  UPDATE
        // inputs
        if (IsKeyDown(KEY_S)) player.pos.y += 2.0f;
        if (IsKeyDown(KEY_W)) player.pos.y -= 2.0f;
        if (IsKeyDown(KEY_D)) player.pos.x += 2.0f;
        if (IsKeyDown(KEY_A)) player.pos.x -= 2.0f;

        // camera
        camera.target = (Vector2){player.pos.x + 20.0f, player.pos.y + 20.0f};

        //                                                  DRAW


        BeginDrawing();
        BeginMode2D(camera);

        ClearBackground(RAYWHITE);

        draw_terrain(mapa, texturas);
        DrawTexture(texturas['p'], player.pos.x, player.pos.y, WHITE);

        // DrawText("this IS a texture!", 360, 370, 10, GRAY);
        EndMode2D();
        EndDrawing();
    }

    for (const auto &[key , texture] : texturas) {
        UnloadTexture(texture);
    }
    // UnloadTexture(texture);

    CloseWindow();

    return 0;
}

TextMap load_assets() {
    TextMap texturas;
    texturas['p'] = LoadTexture("assets/player.png");
    texturas['g'] = LoadTexture("assets/grass.png");
    texturas['w'] = LoadTexture("assets/water.png");
    return texturas;
}

Map generate_terrain() {

    Map mapa(MAX_MAP_WIDTH, Cell(MAX_MAP_HEIGHT, TileMap{'g', true}));
    float l = 0.00f;
    float freq = 0.01f;
    int octaves = 8;

    float max = 0.00f;
    float min = 0.00f;
    float val = 0.00f;

    float a = l;
    for (int x = 0;x < MAX_MAP_WIDTH;x++) {
        float b = 0.00f;
        for (int y = 0; y<MAX_MAP_HEIGHT;y++) {
            val = map(perlinNoise(a,b, octaves), -1.0f, 1.0f, 0.0f, 1.0f);
            if (val >= max) max = val;
            if (val < min) min = val;

            mapa[x][y] = (val > 0.50f)
                        ? TileMap{'g', true}
                        : TileMap{'w', false};

            b += freq;
        }
        a += freq;
    }
    return mapa;
}

void draw_terrain(Map &mapa, TextMap &texturas) {
    int w = 16;
    int h = 16;

    for (int x = 0;x < MAX_MAP_WIDTH;x++) {
        Texture2D *t = nullptr;
        for (int y = 0; y < MAX_MAP_HEIGHT;y++) {
            t = &texturas[mapa[x][y].code];
            DrawTexture(*t, w*x, h*y, WHITE);
        }
    }
}

std::vector<WorldObject> read_items_lua() {
    sol::state lua;
    lua.open_libraries(sol::lib::base);
    lua.script_file("items.lua");

    std::vector<WorldObject> worlds;
    sol::table world = lua["world"];

    for (auto& kv: world) {
        sol::table item = kv.second.as<sol::table>();

        worlds.push_back({
            item["id"],
            item["sprite"]
        });
    }

    for (const auto& obj: worlds) {
        std::cout << "\t\tID:" << obj.id << " | Sprite : "  << obj.sprite << "\n";
    }

    return worlds;
}
