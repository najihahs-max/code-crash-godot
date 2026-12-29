#ifndef CODE_CRASH_GAME_HPP
#define CODE_CRASH_GAME_HPP

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <vector>

namespace godot {

class CodeCrashGame : public Node2D {
    GDCLASS(CodeCrashGame, Node2D)

private:
    struct Platform {
        float x = 0.0f;
        float y = 0.0f;
        float width = 92.0f;
        float velocity_x = 0.0f;
        int type = 0; // 0 normal, 1 moving, 2 fragile, 3 hazard, 4 spikes
        bool cracked = false;
    };

    std::vector<Platform> platforms;
    float player_x = 480.0f;
    float player_y = 390.0f;
    float previous_player_y = 390.0f;
    float velocity_y = 0.0f;
    float camera_y = 0.0f;
    float move_speed = 330.0f;
    float gravity = 1050.0f;
    float invulnerability = 0.0f;
    float topmost_platform_y = 300.0f;
    int lives = 3;
    int score = 0;
    int best_height = 0;
    bool game_over = false;
    bool started = false;

    void create_initial_platforms();
    void spawn_platform(float y);
    void lose_life();
    void restart_game();
    void update_platforms(double delta);
    void update_player(double delta);
    void update_score();
    void draw_platform(const Platform &platform);
    void draw_hud();

protected:
    static void _bind_methods();

public:
    void _ready() override;
    void _process(double delta) override;
    void _draw() override;
};

}

#endif
