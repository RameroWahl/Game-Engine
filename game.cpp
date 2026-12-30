#define is_down(b) input->buttons[b].is_down
#define pressed(b) (input->buttons[b].is_down && input->buttons[b].changed)
#define released(b) (!input->buttons[b].is_down && input->buttons[b].changed)

#define mouse_down(dir) (input->mouse.dir.is_down)
#define mouse_pressed(dir) (input->mouse.dir.is_down && input->mouse.dir.changed)
#define mouse_released(dir) (!input->mouse.dir.is_down && input->mouse.dir.changed)


float player_pos_x = 0.f;
float player_pos_y = 0.f;

bool dragging = false;

float original_pos_x = 0.f;
float original_pos_y = 0.f;

internal void
simulate_game(Input* input, float dt) {
    clear_screen(0xff0000);


    // Calculate current positions and dimensions
    Vec2 blue_pos = game_to_framebuffer(
        player_pos_x, player_pos_y
    );
    Vec2 blue_size = scale_dimensions(5, 5);

    Vec2 white_pos = game_to_framebuffer(30, 30);
    Vec2 white_size = scale_dimensions(10, 10);

    Vec2 white2_pos = game_to_framebuffer(-20, 20);
    Vec2 white2_size = scale_dimensions(8, 8);

    Vec2 mouse = screen_to_game(
        input->mouse.x,
        input->mouse.y
    );

    Vec2 mouse_pos = game_to_framebuffer(mouse.x, mouse.y);

    // Mouse collisions
    bool hovering = point_in_rect(
        mouse_pos, white_pos, white_size
    );

    bool hovering2 = point_in_rect(
        mouse_pos, white2_pos, white2_size
    );

    bool hovering_blue = point_in_rect(
        mouse_pos, blue_pos, blue_size
    );

    if (mouse_pressed(left) && hovering_blue) {
        dragging = true;

        original_pos_x = player_pos_x;
        original_pos_y = player_pos_y;
    }

    if (dragging) {
        player_pos_x = mouse.x;
        player_pos_y = mouse.y;
    }

    if (dragging && mouse_released(left)) {
        dragging = false;

        if (hovering) {
            player_pos_x = 30.f;
            player_pos_y = 30.f;
        }
        else if (hovering2) {
            player_pos_x = -20.f;
            player_pos_y = 20.f;
        }
        else {
            player_pos_x = original_pos_x;
            player_pos_y = original_pos_y;
        }
    }

    blue_pos = game_to_framebuffer(
        player_pos_x, player_pos_y
    );


    // Rectangle collisions
    bool touching =
        rect_collision(blue_pos, blue_size, white_pos, white_size) ||
        rect_collision(blue_pos, blue_size, white2_pos, white2_size);

    // Determine colours
    u32 blue_color = dragging ? 0x00aaff : 0x0800ff;
    u32 white_color = hovering ? 0xff0000 : 0xffffff;
    u32 white2_color = hovering2 ? 0xff0000 : 0xffffff;

    // Render objects
    draw_rect(30, 30, 10, 10, white_color);
    draw_rect(-20, 20, 8, 8, white2_color);

    draw_rect(player_pos_x, player_pos_y, 5, 5, blue_color);

    draw_rect(mouse.x, mouse.y, 1, 1, 0x00ff00);
}