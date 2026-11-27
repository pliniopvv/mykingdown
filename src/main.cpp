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

    InitWindow(screenWidth, screenHeight, "raylib [textures] example - logo raylib");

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

    SetTargetFPS(60);

    // Main game loop
    while (!WindowShouldClose())
    {

        //                                                  UPDATE

        if (IsKeyDown(KEY_S)) player.pos.y += 2.0f;
        if (IsKeyDown(KEY_W)) player.pos.y -= 2.0f;
        if (IsKeyDown(KEY_D)) player.pos.x += 2.0f;
        if (IsKeyDown(KEY_A)) player.pos.x -= 2.0f;



        //                                                  DRAW

        BeginDrawing();

        ClearBackground(RAYWHITE);

        draw_terrain(mapa, texturas);
        DrawTexture(texturas['p'], player.pos.x, player.pos.y, WHITE);

        // DrawText("this IS a texture!", 360, 370, 10, GRAY);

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
    return texturas;
}

Map generate_terrain() {

    Map mapa(MAX_MAP_WIDTH, Cell(MAX_MAP_HEIGHT, 0));

    for (int x = 0;x < MAX_MAP_WIDTH;x++) {
        for (int y = 0; y<MAX_MAP_HEIGHT;y++) {
            mapa[x][y] = 'g';
        }
    }
    return mapa;
}

void draw_terrain(Map &mapa, TextMap &texturas) {
    int w = 32;
    int h = 32;

    for (int x = 0;x < MAX_MAP_WIDTH;x++) {
        Texture2D *t = nullptr;
        for (int y = 0; y < MAX_MAP_HEIGHT;y++) {
            t = &texturas[mapa[x][y]];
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
