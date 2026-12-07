#define main game_main
#include "main.c"
#undef main
static void frame(const char *file) {
    for (int k = 0; k < 3; k++) {
        BeginDrawing(); background(0.016f);
        if (screen == UPGRADE) drawUpgrade(); else drawGame();
        EndDrawing();
    }
    TakeScreenshot(file);
}
int main(void) {
    srand(1); SetConfigFlags(FLAG_WINDOW_HIDDEN); InitWindow(W, H, "preview");
    texPlayer = loadSprite("player.png"); texEnemy = loadSprite("enemy.png"); texBoss = loadSprite("boss.png");
    for (int i = 0; i < 90; i++) stars[i] = (Star){{randf(0,W),randf(0,H)}, randf(8,35), randf(.5f,2)};
    startGame(CAMPAIGN); banner = 0;
    for (int i = 0; i < MAX_ENEMIES; i++) if (enemies[i].active) enemies[i].pos.y += 60;
    addShot((Vector2){playerX, 560}, (Vector2){0,-650}, 2, false, 4);
    frame("shot_play.png");
    level = 10; spawnWave(); banner = 0; enemies[0].pos.y = 205;
    frame("shot_boss.png");
    screen = UPGRADE; frame("shot_upgrade.png");
    printf("tex ids: %u %u %u\n", texPlayer.id, texEnemy.id, texBoss.id);
    CloseWindow(); return 0;
}
