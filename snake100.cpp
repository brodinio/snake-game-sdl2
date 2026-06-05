#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define GAME_AREA_WIDTH 360
#define MAX_SNAKE_LENGTH 100
#define SQUARE_SIZE 20
#define INITIAL_FPS 15  
#define SPEEDUP_INTERVAL 10 
#define SPEEDUP_FACTOR 1.1 



typedef struct {
    int x, y;
    int length;
    int body_x[MAX_SNAKE_LENGTH]; 
    int body_y[MAX_SNAKE_LENGTH]; 
} Player;

typedef struct {
    int x, y;
} Point;

typedef struct {
    int x, y;
    int red_point_spawn_time;  
    int red_point_duration;  
    int effect_type; 
} Red_point;

typedef struct {
    int score;
    int elapsed_time;
} Gamestate;

// Funkcja do rysowania tekstu przy użyciu bitmapy znaków
void DrawString(SDL_Renderer *renderer, SDL_Texture *charset_texture, int x, int y, const char *text) {
    SDL_Rect src_rect, dest_rect;
    src_rect.w = 8; 
    src_rect.h = 8;
    dest_rect.w = 8; 
    dest_rect.h = 8;

    while (*text) {
        char c = *text & 255;  
        src_rect.x = (c % 16) * 8; 
        src_rect.y = (c / 16) * 8; 
        dest_rect.x = x; 
        dest_rect.y = y;

        SDL_RenderCopy(renderer, charset_texture, &src_rect, &dest_rect); 
        x += 8;
        text++;
    }
}

// Funkcja inicjująca grę
void init_game(Player* player, Point* point, Red_point* red_point, Gamestate* state) {
    player->x = (rand() % (GAME_AREA_WIDTH / SQUARE_SIZE)) * SQUARE_SIZE;
    player->y = (SCREEN_HEIGHT / 2) / SQUARE_SIZE * SQUARE_SIZE;
    player->length = 5;

    for (int i = 0; i < player->length; i++) {
        player->body_x[i] = player->x - i * SQUARE_SIZE;
        player->body_y[i] = player->y;
    }

    point->x = rand() % (GAME_AREA_WIDTH / SQUARE_SIZE);
    point->y = rand() % (SCREEN_HEIGHT / SQUARE_SIZE);

    red_point->red_point_spawn_time = SDL_GetTicks();
    red_point->red_point_duration = 0; 

    state->score = 0;
    state->elapsed_time = 0;
}
// Funkcja przesuwająca węża i obsługująca jedzenie punktów
void move_snake(Player* player, SDL_Scancode* current_direction, Point* point, Gamestate* state) {
    int new_x = player->x;
    int new_y = player->y;

    
    if (*current_direction == SDL_SCANCODE_UP)
        new_y -= SQUARE_SIZE;
    else if (*current_direction == SDL_SCANCODE_DOWN)
        new_y += SQUARE_SIZE;
    else if (*current_direction == SDL_SCANCODE_LEFT)
        new_x -= SQUARE_SIZE;
    else if (*current_direction == SDL_SCANCODE_RIGHT)
        new_x += SQUARE_SIZE;

    if (new_x < 0 || new_x >= GAME_AREA_WIDTH || new_y < 0 || new_y >= SCREEN_HEIGHT) {
        if (*current_direction == SDL_SCANCODE_UP || *current_direction == SDL_SCANCODE_DOWN) {
            // Skręt w prawo lub w lewo, gdy idzie w pionie
            if (player->x + SQUARE_SIZE < GAME_AREA_WIDTH) {
                *current_direction = SDL_SCANCODE_RIGHT;
                new_x = player->x + SQUARE_SIZE;
                new_y = player->y; 
            } else if (player->x - SQUARE_SIZE >= 0) {
                *current_direction = SDL_SCANCODE_LEFT;
                new_x = player->x - SQUARE_SIZE;
                new_y = player->y;
            }
        } else if (*current_direction == SDL_SCANCODE_LEFT || *current_direction == SDL_SCANCODE_RIGHT) {
            // Skręt w górę lub w dół, gdy idzie w poziomie
            if (player->y + SQUARE_SIZE < SCREEN_HEIGHT) {
                *current_direction = SDL_SCANCODE_DOWN;
                new_x = player->x; 
                new_y = player->y + SQUARE_SIZE;
            } else if (player->y - SQUARE_SIZE >= 0) {
                *current_direction = SDL_SCANCODE_UP;
                new_x = player->x;
                new_y = player->y - SQUARE_SIZE;
            }
        }
    }

    // Przesuwanie ciała węża
    for (int i = player->length - 1; i > 0; i--) {
        player->body_x[i] = player->body_x[i - 1];
        player->body_y[i] = player->body_y[i - 1];
    }

    // Aktualizacja głowy węża
    player->x = new_x;
    player->y = new_y;
    player->body_x[0] = player->x;
    player->body_y[0] = player->y;

    // Sprawdzanie czy wąż zjadł punkt
    if (player->x == point->x * SQUARE_SIZE && player->y == point->y * SQUARE_SIZE) {
        player->length++; 
        state->score++;   

        
        point->x = rand() % (GAME_AREA_WIDTH / SQUARE_SIZE);
        point->y = rand() % (SCREEN_HEIGHT / SQUARE_SIZE);
    }
    
}
void red_dot(Player* player, Red_point* red_point, double* current_fps, Gamestate* state){
    int current_time = SDL_GetTicks();

    // Sprawdzanie czy czerwona kropka powinna się pojawić
    if (current_time - red_point->red_point_spawn_time >= 10000 && red_point->red_point_duration == 0) {
        red_point->x = rand() % (GAME_AREA_WIDTH / SQUARE_SIZE);
        red_point->y = rand() % (SCREEN_HEIGHT / SQUARE_SIZE);
        red_point->effect_type = rand() % 2; 
        red_point->red_point_duration = current_time; 
    }

    // Sprawdzanie czy czerwona kropka powinna zniknąć po 10 sekundach
    if (red_point->red_point_duration > 0 && current_time - red_point->red_point_duration >= 10000) {
        red_point->x = -1; 
        red_point->y = -1;
        red_point->red_point_spawn_time = current_time; 
        red_point->red_point_duration = 0; 
    }

    // Sprawdzenie czy wąż zjadł czerwoną kropkę
    if (player->x == red_point->x * SQUARE_SIZE && player->y == red_point->y * SQUARE_SIZE) {
        if(red_point->effect_type == 0){
            player->length--;
        } 
        else if(red_point->effect_type == 1){
            *current_fps /= 1.2; 
            if (*current_fps < 5) { 
                *current_fps = 5;
            }
        }

        red_point->x = -1; 
        red_point->y = -1;
        red_point->red_point_spawn_time = current_time; 
        red_point->red_point_duration = 0;
        state->score += 5;
    }

}
// Funkcja sprawdzająca kolizje węża z samym sobą
int check_collision(Player* player) {
    for (int i = 1; i < player->length; i++) {
        if (player->x == player->body_x[i] && player->y == player->body_y[i])
            return 1;
    }
    if(player->length == 0){
        return 1;
    }
    return 0;
}


// Funkcja renderująca grę
void render_game(SDL_Renderer* renderer, SDL_Texture *charset_texture, Point* point, Red_point* red_point, Player* player, Gamestate* state) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); 
    SDL_RenderClear(renderer);

    // Rysowanie pola gry
    SDL_Rect game_area = {0, 0, GAME_AREA_WIDTH, SCREEN_HEIGHT};
    SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
    SDL_RenderFillRect(renderer, &game_area);

    // Rysowanie węża (zielony)
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    for (int i = 0; i < player->length; i++) {
        SDL_Rect playerRect = {player->body_x[i], player->body_y[i], SQUARE_SIZE, SQUARE_SIZE};
        SDL_RenderFillRect(renderer, &playerRect);
    }

    // Rysowanie punktu (niebieski)
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_Rect pointRect = {point->x * SQUARE_SIZE, point->y * SQUARE_SIZE, SQUARE_SIZE, SQUARE_SIZE};
    SDL_RenderFillRect(renderer, &pointRect);

    // Rysowanie czerwonego punktu
    if (red_point->x >= 0 && red_point->y >= 0) {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_Rect red_pointRect = {red_point->x * SQUARE_SIZE, red_point->y * SQUARE_SIZE, SQUARE_SIZE, SQUARE_SIZE};
        SDL_RenderFillRect(renderer, &red_pointRect);
    }

    // Panel informacyjny (zielony)
    SDL_Rect info_panel = {GAME_AREA_WIDTH, 0, SCREEN_WIDTH - GAME_AREA_WIDTH, SCREEN_HEIGHT};
    SDL_SetRenderDrawColor(renderer, 0, 128, 0, 255);
    SDL_RenderFillRect(renderer, &info_panel);

    SDL_Surface* screen = SDL_GetWindowSurface(SDL_GetWindowFromID(1));
    DrawString(renderer, charset_texture, GAME_AREA_WIDTH + 5, 60, "MANDATORY REQUIREMENTS: 1, 2, 3, 4");
    DrawString(renderer, charset_texture, GAME_AREA_WIDTH + 5, 80, "OPTIONAL REQUIREMENTS: A, B, C, D");
    char score_text[64]; 
    snprintf(score_text, sizeof(score_text), "SCORE: %d", state->score); 
    DrawString(renderer, charset_texture, GAME_AREA_WIDTH + 5, 120, score_text); 
    char time_text[64];
    snprintf(time_text, sizeof(time_text), "TIME: %d s", state->elapsed_time);
    DrawString(renderer, charset_texture, GAME_AREA_WIDTH + 5, 140, time_text);
    SDL_UpdateWindowSurface(SDL_GetWindowFromID(1));

     
    int current_time = SDL_GetTicks();
    int elapsed_time = (current_time - red_point->red_point_duration);
    float progress_percentage = 1.0f;

    if (red_point->red_point_duration > 0) {
        progress_percentage = 1.0f - (elapsed_time / 10000.0f);
        if (progress_percentage < 0) progress_percentage = 0;
    }

    // Rysowanie tła paska postępu (szary)
    SDL_Rect bar_background = {GAME_AREA_WIDTH + 5, 200, 100, 10};
    SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
    SDL_RenderFillRect(renderer, &bar_background);

    // Rysowanie paska postępu (czerwony)
    if (progress_percentage > 0) {
        SDL_Rect bar_fill = {GAME_AREA_WIDTH + 5, 200, (int)(100 * progress_percentage), 10};
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &bar_fill);
    }


    SDL_RenderPresent(renderer); 
}


int main(int argc, char** argv) {
    srand(time(NULL));

    

    SDL_Window* window = SDL_CreateWindow("Snake Game",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          SCREEN_WIDTH, SCREEN_HEIGHT,
                                          SDL_WINDOW_SHOWN);
    
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    

    
    SDL_Surface* charset = SDL_LoadBMP("./cs8x8.bmp");
    
    SDL_SetColorKey(charset, SDL_TRUE, 0x000000);
    
    SDL_Texture* charset_texture = SDL_CreateTextureFromSurface(renderer, charset);
    SDL_FreeSurface(charset); 
    
 

    Player player;
    Point point;
    Red_point red_point;
    Gamestate state;

    init_game(&player, &point, &red_point, &state);

    SDL_Event e;
    int game_start_time = SDL_GetTicks();
    SDL_Scancode current_direction = SDL_SCANCODE_RIGHT;
    double current_fps = INITIAL_FPS;
    int last_speedup_time = game_start_time;
    int start_time = 0; 

    int quit = 0;

    while (!quit) {
    start_time = SDL_GetTicks();

    
    state.elapsed_time = (SDL_GetTicks() - game_start_time) / 1000.0; 
   
    while (SDL_PollEvent(&e) != 0) {
        if (e.type == SDL_QUIT) {
            quit = 1;
        } else if (e.type == SDL_KEYDOWN) {
            if (e.key.keysym.scancode == SDL_SCANCODE_UP && current_direction != SDL_SCANCODE_DOWN) {
                current_direction = SDL_SCANCODE_UP;
            } else if (e.key.keysym.scancode == SDL_SCANCODE_DOWN && current_direction != SDL_SCANCODE_UP) {
                current_direction = SDL_SCANCODE_DOWN;
            } else if (e.key.keysym.scancode == SDL_SCANCODE_LEFT && current_direction != SDL_SCANCODE_RIGHT) {
                current_direction = SDL_SCANCODE_LEFT;
            } else if (e.key.keysym.scancode == SDL_SCANCODE_RIGHT && current_direction != SDL_SCANCODE_LEFT) {
                current_direction = SDL_SCANCODE_RIGHT;
            } else if (e.key.keysym.scancode == SDL_SCANCODE_N) {
                init_game(&player, &point, &red_point, &state);
                current_direction = SDL_SCANCODE_RIGHT;
                game_start_time = SDL_GetTicks();
                last_speedup_time = game_start_time;
                current_fps = INITIAL_FPS;
            } else if (e.key.keysym.scancode == SDL_SCANCODE_Q) {
                quit = 1;
            }
        }
    }

    
    move_snake(&player, &current_direction, &point, &state);
    red_dot(&player, &red_point, &current_fps, &state);

    
    if (check_collision(&player)) {
        
        SDL_Event e_menu;
        int waiting_for_input = 1;
        while (waiting_for_input) {
            while (SDL_PollEvent(&e_menu) != 0) {
                if (e_menu.type == SDL_QUIT) {
                    quit = 1;
                    waiting_for_input = 0;
                } else if (e_menu.type == SDL_KEYDOWN) {
                    if (e_menu.key.keysym.scancode == SDL_SCANCODE_N) {
                        
                        init_game(&player, &point, &red_point, &state);
                        current_direction = SDL_SCANCODE_RIGHT;
                        game_start_time = SDL_GetTicks();
                        last_speedup_time = game_start_time;
                        current_fps = INITIAL_FPS;
                        waiting_for_input = 0;
                    } else if (e_menu.key.keysym.scancode == SDL_SCANCODE_Q) {
                        quit = 1;
                        waiting_for_input = 0;
                    }
                }
            }
        }
    }

    
    render_game(renderer, charset_texture, &point, &red_point, &player, &state);

    
    if ((SDL_GetTicks() - last_speedup_time) >= SPEEDUP_INTERVAL * 1000) {
        current_fps *= SPEEDUP_FACTOR;
        last_speedup_time = SDL_GetTicks();
    }

    
    int frame_time = SDL_GetTicks() - start_time;
    if (frame_time < 1000 / current_fps) {
        SDL_Delay((1000 / current_fps) - frame_time);
    }
}

    SDL_DestroyTexture(charset_texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

return 0;
}


