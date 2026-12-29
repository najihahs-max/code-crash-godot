
#include "code_crash_game.hpp"
#include <godot_cpp/classes/font.hpp>

#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/theme_db.hpp>
#include <godot_cpp/core/math.hpp>
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/rect2.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/vector2.hpp>

#include <algorithm>
#include <random>

using namespace godot;

namespace {
    constexpr float SCREEN_W = 960.0f;
    constexpr float SCREEN_H = 540.0f;
    constexpr float PLAYER_RADIUS = 17.0f;
    std::mt19937 rng{ std::random_device{}() };

    float random_float(float low, float high) {
        std::uniform_real_distribution<float> dist(low, high);
        return dist(rng);
    }

    int random_int(int low, int high) {
        std::uniform_int_distribution<int> dist(low, high);
        return dist(rng);
    }
}

void CodeCrashGame::_bind_methods() {
}

void CodeCrashGame::_ready() {
    set_process(true);
    restart_game();
}

void CodeCrashGame::restart_game() {
    platforms.clear();
    player_x = SCREEN_W * 0.5f;
    player_y = 390.0f;
    previous_player_y = player_y;
    velocity_y = 0.0f;
    camera_y = 0.0f;
    lives = 3;
    score = 0;
    best_height = 0;
    invulnerability = 0.0f;
    game_over = false;
    started = true;
    topmost_platform_y = 310.0f;
    create_initial_platforms();
    queue_redraw();
}

void CodeCrashGame::create_initial_platforms() {
    Platform base;
    base.x = 430.0f;
    base.y = 470.0f;
    base.width = 100.0f;
    base.type = 0;
    platforms.push_back(base);

    for (int i = 0; i < 9; ++i) {
        spawn_platform(390.0f - static_cast<float>(i) * 78.0f);
    }
}

void CodeCrashGame::spawn_platform(float y) {
    Platform p;
    p.x = random_float(35.0f, SCREEN_W - 125.0f);
    p.y = y;
    p.width = random_float(76.0f, 108.0f);
    p.type = random_int(0, 100) < 48 ? 0 :
             random_int(0, 100) < 45 ? 1 :
             random_int(0, 100) < 65 ? 2 :
             random_int(0, 100) < 78 ? 3 : 4;

    if (p.type == 1) {
        p.velocity_x = random_float(75.0f, 135.0f) * (random_int(0, 1) ? 1.0f : -1.0f);
    }
    platforms.push_back(p);
    topmost_platform_y = std::min(topmost_platform_y, y);
}

void CodeCrashGame::lose_life() {
    if (invulnerability > 0.0f || game_over) {
        return;
    }

    --lives;
    invulnerability = 1.25f;

    if (lives <= 0) {
        lives = 0;
        game_over = true;
        return;
    }

    // Give the player a safe recovery bounce.
    player_y = camera_y + 260.0f;
    previous_player_y = player_y;
    velocity_y = -360.0f;
}

void CodeCrashGame::update_platforms(double delta) {
    for (Platform &p : platforms) {
        if (p.type == 1) {
            p.x += p.velocity_x * static_cast<float>(delta);
            if (p.x < 8.0f || p.x + p.width > SCREEN_W - 8.0f) {
                p.velocity_x *= -1.0f;
                p.x = Math::clamp(p.x, 8.0f, SCREEN_W - p.width - 8.0f);
            }
        }
    }

    platforms.erase(
        std::remove_if(platforms.begin(), platforms.end(),
            [this](const Platform &p) { return p.y > camera_y + SCREEN_H + 120.0f; }),
        platforms.end()
    );

    if (topmost_platform_y > camera_y - 760.0f) {
        spawn_platform(topmost_platform_y - random_float(72.0f, 100.0f));
    }
}

void CodeCrashGame::update_player(double delta) {
    Input *input = Input::get_singleton();
    float direction = 0.0f;

    if (input->is_key_pressed(Key::KEY_LEFT) || input->is_key_pressed(Key::KEY_A)) {
        direction -= 1.0f;
    }
    if (input->is_key_pressed(Key::KEY_RIGHT) || input->is_key_pressed(Key::KEY_D)) {
        direction += 1.0f;
    }

    player_x += direction * move_speed * static_cast<float>(delta);

    // Wrap around the screen edges.
    if (player_x < -PLAYER_RADIUS) player_x = SCREEN_W + PLAYER_RADIUS;
    if (player_x > SCREEN_W + PLAYER_RADIUS) player_x = -PLAYER_RADIUS;

    previous_player_y = player_y;
    velocity_y += gravity * static_cast<float>(delta);
    player_y += velocity_y * static_cast<float>(delta);

    // Camera follows the player upward.
    if (player_y < camera_y + 245.0f) {
        camera_y = player_y - 245.0f;
    }

    // Check platform landings while falling.
    if (velocity_y > 0.0f) {
        for (size_t i = 0; i < platforms.size(); ++i) {
            Platform &p = platforms[i];
            const bool horizontal_overlap =
                player_x + PLAYER_RADIUS > p.x &&
                player_x - PLAYER_RADIUS < p.x + p.width;
            const bool crossed_top =
                previous_player_y + PLAYER_RADIUS <= p.y &&
                player_y + PLAYER_RADIUS >= p.y;

            if (!horizontal_overlap || !crossed_top) {
                continue;
            }

            if (p.type == 3 || p.type == 4) {
                lose_life();
                break;
            }

            const float impact_speed = velocity_y;

            if (p.type == 2) {
                if (impact_speed > 690.0f) {
                    // Strong momentum breaks a fragile platform.
                    p.cracked = true;
                    p.width = 0.0f;
                    velocity_y = -430.0f;
                } else {
                    // Lower momentum cracks it and reduces the bounce.
                    p.cracked = true;
                    velocity_y = -300.0f;
                }
            } else {
                const float bonus = Math::clamp(impact_speed * 0.16f, 0.0f, 220.0f);
                velocity_y = -(500.0f + bonus);
            }

            player_y = p.y - PLAYER_RADIUS;
            break;
        }
    }

    if (invulnerability > 0.0f) {
        invulnerability -= static_cast<float>(delta);
    }

    // Falling below the visible play area costs a life.
    if (player_y - camera_y > SCREEN_H + 90.0f) {
        lose_life();
    }
}

void CodeCrashGame::update_score() {
    const int height_score = std::max(0, static_cast<int>((390.0f - player_y) / 10.0f));
    score = std::max(score, height_score);
    best_height = std::max(best_height, score);
}

void CodeCrashGame::draw_platform(const Platform &p) {
    if (p.width <= 0.0f) return;

    const float screen_y = p.y - camera_y;
    if (screen_y < -40.0f || screen_y > SCREEN_H + 40.0f) return;

    Color color;
    switch (p.type) {
        case 1: color = Color(0.25f, 0.75f, 0.95f); break; // moving
        case 2: color = p.cracked ? Color(0.95f, 0.65f, 0.25f) : Color(0.85f, 0.75f, 0.35f); break;
        case 3: color = Color(0.9f, 0.18f, 0.22f); break; // hazard
        case 4: color = Color(0.65f, 0.12f, 0.2f); break; // spikes
        default: color = Color(0.25f, 0.82f, 0.48f); break;
    }

    draw_rect(Rect2(Vector2(p.x, screen_y), Vector2(p.width, 13.0f)), color, true);
    draw_rect(Rect2(Vector2(p.x, screen_y + 9.0f), Vector2(p.width, 5.0f)),
              Color(0.08f, 0.12f, 0.2f, 0.45f), true);

    if (p.type == 2 && p.cracked) {
        draw_line(Vector2(p.x + p.width * 0.45f, screen_y + 1.0f),
                  Vector2(p.x + p.width * 0.55f, screen_y + 11.0f),
                  Color(0.25f, 0.16f, 0.12f), 2.0f);
    }

    if (p.type == 4) {
        for (float x = p.x + 7.0f; x < p.x + p.width - 5.0f; x += 17.0f) {
            PackedVector2Array triangle;
            triangle.push_back(Vector2(x, screen_y));
            triangle.push_back(Vector2(x + 8.0f, screen_y - 12.0f));
            triangle.push_back(Vector2(x + 16.0f, screen_y));
            draw_colored_polygon(triangle, Color(0.95f, 0.25f, 0.28f));
        }
    }
}

void CodeCrashGame::draw_hud() {
    Ref<Font> font = ThemeDB::get_singleton()->get_fallback_font();
    draw_string(font, Vector2(24.0f, 38.0f), "CODE CRASH", HORIZONTAL_ALIGNMENT_LEFT, -1, 24, Color(1, 1, 1));
    draw_string(font, Vector2(24.0f, 70.0f), "SCORE: " + String::num_int64(score), HORIZONTAL_ALIGNMENT_LEFT, -1, 18, Color(0.9f, 0.95f, 1));
    draw_string(font, Vector2(24.0f, 98.0f), "LIVES: " + String::num_int64(lives), HORIZONTAL_ALIGNMENT_LEFT, -1, 18, Color(1.0f, 0.55f, 0.6f));
    draw_string(font, Vector2(24.0f, SCREEN_H - 18.0f), "MOVE: A/D or LEFT/RIGHT", HORIZONTAL_ALIGNMENT_LEFT, -1, 15, Color(0.78f, 0.84f, 0.95f));
}

void CodeCrashGame::_draw() {
    draw_rect(Rect2(Vector2(0, 0), Vector2(SCREEN_W, SCREEN_H)), Color(0.055f, 0.08f, 0.16f), true);

    // Simple stars in the background.
    for (int i = 0; i < 38; ++i) {
        const float x = static_cast<float>((i * 137) % 947);
        const float y = static_cast<float>((i * 71) % 520);
        draw_circle(Vector2(x, y), 1.5f, Color(0.7f, 0.82f, 1.0f, 0.55f));
    }

    for (const Platform &p : platforms) {
        draw_platform(p);
    }

    const float player_screen_y = player_y - camera_y;
    const bool blink = invulnerability > 0.0f && (static_cast<int>(invulnerability * 12.0f) % 2 == 0);

    if (!blink) {
        // Simple original placeholder character, drawn entirely by Godot.
        draw_circle(Vector2(player_x, player_screen_y), PLAYER_RADIUS, Color(1.0f, 0.78f, 0.35f));
        draw_circle(Vector2(player_x - 6.0f, player_screen_y - 3.0f), 3.0f, Color(0.12f, 0.15f, 0.22f));
        draw_circle(Vector2(player_x + 6.0f, player_screen_y - 3.0f), 3.0f, Color(0.12f, 0.15f, 0.22f));
        draw_arc(Vector2(player_x, player_screen_y + 2.0f), 7.0f, 0.25f, 2.9f, 16, Color(0.12f, 0.15f, 0.22f), 2.0f);
    }

    draw_hud();

    if (game_over) {
        draw_rect(Rect2(Vector2(0, 0), Vector2(SCREEN_W, SCREEN_H)), Color(0.02f, 0.025f, 0.06f, 0.82f), true);
        Ref<Font> font = ThemeDB::get_singleton()->get_fallback_font();
        draw_string(font, Vector2(350, 225), "GAME OVER", HORIZONTAL_ALIGNMENT_LEFT, -1, 42, Color(1.0f, 0.35f, 0.4f));
        draw_string(font, Vector2(355, 275), "FINAL SCORE: " + String::num_int64(score), HORIZONTAL_ALIGNMENT_LEFT, -1, 22, Color(1, 1, 1));
        draw_string(font, Vector2(325, 325), "PRESS R TO PLAY AGAIN", HORIZONTAL_ALIGNMENT_LEFT, -1, 20, Color(0.75f, 0.88f, 1));
    }
}

void CodeCrashGame::_process(double delta) {
    Input *input = Input::get_singleton();

    if (game_over) {
        if (input->is_key_pressed(Key::KEY_R)) {
            restart_game();
        }
    } else if (started) {
        update_platforms(delta);
        update_player(delta);
        update_score();
    }

    queue_redraw();
}
