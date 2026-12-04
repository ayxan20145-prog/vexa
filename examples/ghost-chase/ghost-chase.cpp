/*=============================================*\

 vexa implementation of *ghost-chase*

 Copyright (c) 29.11.2026 @ayxan20145-prog

\*=============================================*/

#include "vexa/vexa.hpp"
#include <string>
#include <filesystem>
#include <vector>
#include <cstdlib>
#include <print>

using namespace vexa;

#define TILE_SIZE 50

int score = 0;

const char* maze[] = {
    "####################",
    "#........##........#",
    "#.##.###.##.###.##.#",
    "#........##........#",
    "#.##.##......##.##.#",
    "#......##--##......#",
    "####.###----###.####",
    "#......######......#",
    "#.##.##......##.##.#",
    "#........##........#",
    "#.##.###.##.###.##.#",
    "#........##........#",
    "####################"
};

typedef struct {
    Circle circle;
    Rect rect;
    bool eaten;
} Point;

std::vector<Point> points;

enum class Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

std::filesystem::path findProjectRoot()
{
    std::filesystem::path current = os::execPath().cstr();

    while (!current.empty()) {
        if (std::filesystem::exists(current / ".clangd")) {
            return current;
        }

        const std::filesystem::path parent = current.parent_path();

        if (parent == current) {
            break;
        }

        current = parent;
    }

    return {};
};

class Player {
    private:
        Vec2 position;
        Direction direction = Direction::LEFT;
        float speed = 0.3;
        std::string texture_path = "/examples/ghost-chase/assets/player-left.png";
    public:
        Player(Vec2 pos)
        {
            position = pos;
        }

        void move(void)
        {
            Vec2 position2 = position;

            switch (direction) {
                case Direction::UP: position2.y -= speed; break;
                case Direction::DOWN: position2.y += speed; break;
                case Direction::LEFT: position2.x -= speed; break;
                case Direction::RIGHT: position2.x += speed; break;
            }

            Rect player_rect = Rect{position2, {40, 40}};
            for (int row = 0; row < sizeof(maze) / sizeof(maze[0]); row++) {
                for (int col = 0; maze[row][col] != '\0'; col++) {
                    if (maze[row][col] == '#') {
                        Rect wall = Rect{col * TILE_SIZE, row * TILE_SIZE, TILE_SIZE, TILE_SIZE};
                        if (player_rect.collides(wall)) {
                            return;
                        }
                    }
                }
            }
            for (int i = 0; i < points.size(); i++) {
                if (!points[i].eaten && player_rect.collides(points[i].rect)) {
                    score++;
                    points[i].eaten = true;
                }
            }

            position = position2;
        }

        void set_texture_path(std::string path)
        {
            texture_path = path;
        }

        void set_direction(Direction dir)
        {
            direction = dir;
            switch (direction) {
                case Direction::UP: set_texture_path("/examples/ghost-chase/assets/player-up.png"); break;
                case Direction::DOWN: set_texture_path("/examples/ghost-chase/assets/player-down.png"); break;
                case Direction::LEFT: set_texture_path("/examples/ghost-chase/assets/player-left.png"); break;
                case Direction::RIGHT: set_texture_path("/examples/ghost-chase/assets/player-right.png"); break;
            }
        }

        Vec2 get_position(void)
        {
            return position;
        }

        std::string get_texture_path(void)
        {
            return texture_path;
        }

        Direction get_direction(void)
        {
            return direction;
        }
};

enum class GhostMode {
    EXIT_BOX,
    CHASE,
    SCATTER
};

class Ghost {
    private:
        Vec2 position;
        float speed;
        std::string texture_path;
        Direction direction = Direction::UP;
    public:
        GhostMode mode = GhostMode::EXIT_BOX;
        
        Ghost(Vec2 pos, float spd, std::string tex_path)
        {
            position = pos;
            speed = spd;
            texture_path = tex_path;
        }

        void move(Vec2 target)
        {
            Direction directions[] = {Direction::UP, Direction::DOWN, Direction::LEFT, Direction::RIGHT};
            Direction best_direction = direction;
            float best_distance = 340282346638528859811704183484516925440123.0;
            bool found = false;

            for (int i = 0; i < 4; i++) {
                Direction dir = directions[i];
                if (dir == opposite_direction(direction)) {
                    continue;
                }

                Vec2 next_pos = next_position(position, dir);
                if (!hits_wall(next_pos)) {
                    float dx = target.x - next_pos.x;
                    float dy = target.y - next_pos.y;
                    float distance = dx * dx + dy * dy;
                    if (distance < best_distance) {
                        best_distance = distance;
                        best_direction = dir;
                        found = true;
                    }
                }
            }

            if (!found) {
                best_direction = opposite_direction(direction);
            }

            Vec2 next_pos = next_position(position, best_direction);
            if (!hits_wall(next_pos)) {
                direction = best_direction;
                position = next_pos;
            }
        }

        bool hits_wall(Vec2 pos)
        {
            Rect ghost_rect = Rect{pos, {40, 40}};
            for (int row = 0; row < sizeof(maze) / sizeof(maze[0]); row++) {
                for (int col = 0; maze[row][col] != '\0'; col++) {
                    if (maze[row][col] == '#') {
                        Rect wall = Rect{col * TILE_SIZE, row * TILE_SIZE, TILE_SIZE, TILE_SIZE};
                        if (ghost_rect.collides(wall)) {
                            return true;
                        }
                    }
                }
            }
            return false;
        }

        bool collides_with_player(Player player)
        {
            Rect ghost_rect = Rect{position, {40, 40}};
            Rect player_rect = Rect{player.get_position(), {40, 40}};
            return ghost_rect.collides(player_rect);
        }

        Direction opposite_direction(Direction dir)
        {
            switch (dir) {
                case Direction::UP: return Direction::DOWN;
                case Direction::DOWN: return Direction::UP;
                case Direction::LEFT: return Direction::RIGHT;
                case Direction::RIGHT: return Direction::LEFT;
            }
            return Direction::UP;
        }

        Vec2 next_position(Vec2 pos, Direction direction)
        {
            switch (direction) {
                case Direction::UP: pos.y -= speed; break;
                case Direction::DOWN: pos.y += speed; break;
                case Direction::LEFT: pos.x -= speed; break;
                case Direction::RIGHT: pos.x += speed; break;
            }
            return pos;
        }

        void set_texture_path(std::string path)
        {
            texture_path = path;
        }

        Vec2 get_position(void)
        {
           return position;
        }

        std::string get_texture_path(void)
        {
            return texture_path;
        }

        Direction get_direction(void)
        {
            return direction;
        }
};

class RedGhost : public Ghost {
    public:
        RedGhost(Vec2 pos) : Ghost(pos, 0.3, "/examples/ghost-chase/assets/red-ghost-left.png")
        {}

        void move2(Player player)
        {
            if (mode == GhostMode::CHASE) {
                move(player.get_position());
            } else if (mode == GhostMode::SCATTER) {
                move({50, 50});
                if ((int)get_position().x == 50 && (int)get_position().y == 50) {
                    mode = GhostMode::CHASE;
                }
            } else {
                move({455, 205});
                if ((int)get_position().x == 455 && (int)get_position().y == 205) {
                    mode = GhostMode::SCATTER;
                }
            }
            switch (get_direction()) {
                case Direction::UP: set_texture_path("/examples/ghost-chase/assets/red-ghost-up.png"); break;
                case Direction::DOWN: set_texture_path("/examples/ghost-chase/assets/red-ghost-down.png"); break;
                case Direction::LEFT: set_texture_path("/examples/ghost-chase/assets/red-ghost-left.png"); break;
                case Direction::RIGHT: set_texture_path("/examples/ghost-chase/assets/red-ghost-right.png"); break;
            }
        }
};

class PinkGhost : public Ghost {
    public:
        PinkGhost(Vec2 pos) : Ghost(pos, 0.3, "/examples/ghost-chase/assets/pink-ghost-left.png")
        {}

        void move2(Player player)
        {
            if (mode == GhostMode::CHASE) {
                Direction player_dir = player.get_direction();
                Vec2 target = player.get_position();
                switch (player_dir) {
                    case Direction::UP: target.y -= 4; break;
                    case Direction::DOWN: target.y += 4; break;
                    case Direction::LEFT: target.x -= 4; break;
                    case Direction::RIGHT: target.x += 4; break;
                }
                move(target);
            } else if (mode == GhostMode::SCATTER) {
                move({900, 50});
                if ((int)get_position().x == 900 && (int)get_position().y == 50) {
                    mode = GhostMode::CHASE;
                }
            } else {
                move({455, 205});
                if ((int)get_position().x == 455 && (int)get_position().y == 205) {
                    mode = GhostMode::SCATTER;
                }
            }
            switch (get_direction()) {
                case Direction::UP: set_texture_path("/examples/ghost-chase/assets/pink-ghost-up.png"); break;
                case Direction::DOWN: set_texture_path("/examples/ghost-chase/assets/pink-ghost-down.png"); break;
                case Direction::LEFT: set_texture_path("/examples/ghost-chase/assets/pink-ghost-left.png"); break;
                case Direction::RIGHT: set_texture_path("/examples/ghost-chase/assets/pink-ghost-right.png"); break;
            }
        }
};

int main()
{
    initVX(Subsys::VIDEO);

    auto window = Window{}
        .setSize({1000, 650})
        .setRenderer(Renderer::Cfg{})
        .create();

    auto& gfx = window.renderer();

    Player player = Player  ({480, 405});
    RedGhost red_ghost = RedGhost({400, 301});
    PinkGhost pink_ghost = PinkGhost({450, 301});

    std::filesystem::path projectRoot = findProjectRoot();

    for (int row = 0; row < sizeof(maze) / sizeof(maze[0]); row++) {
        for (int col = 0; maze[row][col] != '\0'; col++) {
            if (maze[row][col] == '.') {
                Vec2 point_pos = {col * TILE_SIZE + TILE_SIZE / 2, row * TILE_SIZE + TILE_SIZE / 2};
                points.push_back(Point{Circle{point_pos, 7}, Rect{point_pos.x - 7, point_pos.y - 7, 14, 14}, false});
            }
        }
    }

    bool running = true;
    while (running)
    {
        while (auto event = Event::Poll()) {
            switch (event->type())
            {
                case Event::QUIT: { running = false; }

                case Event::KEY_DOWN: {
                    if (event->kb().key == Key::ESC) { running = false; }
                    if (event->kb().key == Key::UP) { player.set_direction(Direction::UP); }
                    if (event->kb().key == Key::DOWN) { player.set_direction(Direction::DOWN); }
                    if (event->kb().key == Key::LEFT) { player.set_direction(Direction::LEFT); }
                    if (event->kb().key == Key::RIGHT) { player.set_direction(Direction::RIGHT); }
                }

                default: { break; }
            }
        }
        std::string asset_path = projectRoot.string() + player.get_texture_path();
        Texture texture = gfx.createTexture(Image::Load(asset_path.c_str()));
        std::string red_ghost_asset_path = projectRoot.string() + red_ghost.get_texture_path();
        Texture red_ghost_texture = gfx.createTexture(Image::Load(red_ghost_asset_path.c_str()));
        std::string pink_ghost_asset_path = projectRoot.string() + pink_ghost.get_texture_path();
        Texture pink_ghost_texture = gfx.createTexture(Image::Load(pink_ghost_asset_path.c_str()));

        player.move();
        red_ghost.move2(player);
        pink_ghost.move2(player);

        gfx.start(Color::BLACK);
        gfx.drawTexture(texture, Rect{}, Rect{player.get_position(), {40, 40}});
        gfx.drawTexture(red_ghost_texture, Rect{}, Rect{red_ghost.get_position(), {40, 40}});
        gfx.drawTexture(pink_ghost_texture, Rect{}, Rect{pink_ghost.get_position(), {40, 40}});

        for (int row = 0; row < sizeof(maze) / sizeof(maze[0]); row++) {
            for (int col = 0; maze[row][col] != '\0'; col++) {
                if (maze[row][col] == '#') {
                    gfx.rectFill(
                        Rect{col * TILE_SIZE, row * TILE_SIZE, TILE_SIZE, TILE_SIZE},
                        Color::BLUE
                    );
                }
            }
        }
        for (int i = 0; i < points.size(); i++) {
            if (!points[i].eaten) {
                gfx.circleFill(points[i].circle, Color::YELLOW, Circle::PERFECT);
            }
        }

        if (red_ghost.collides_with_player(player) || pink_ghost.collides_with_player(player)) {
            break;
        }

        gfx.finish();
    }
    std::println("Game Over! Your score: {}", score);
}
