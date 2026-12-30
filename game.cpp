#define is_down(b) input->buttons[b].is_down
#define pressed(b) (input->buttons[b].is_down && input->buttons[b].changed)
#define released(b) (!input->buttons[b].is_down && input->buttons[b].changed)

#define mouse_down(dir) (input->mouse.dir.is_down)
#define mouse_pressed(dir) (input->mouse.dir.is_down && input->mouse.dir.changed)
#define mouse_released(dir) (!input->mouse.dir.is_down && input->mouse.dir.changed)


float player_pos_x = 0.f;
float player_pos_y = 0.f;

internal void
simulate_game(Input* input, float dt) {
    clear_screen(0xff0000);

    // Process movement
    float speed = 50.f;

    if (is_down(BUTTON_UP)) player_pos_y += speed * dt;
    if (is_down(BUTTON_DOWN)) player_pos_y -= speed * dt;
    if (is_down(BUTTON_RIGHT)) player_pos_x += speed * dt;
    if (is_down(BUTTON_LEFT)) player_pos_x -= speed * dt;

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

    // Rectangle collisions
    bool touching =
        rect_collision(blue_pos, blue_size, white_pos, white_size) ||
        rect_collision(blue_pos, blue_size, white2_pos, white2_size);

    // Mouse collisions
    bool hovering = point_in_rect(
        mouse_pos, white_pos, white_size
    );

    bool hovering2 = point_in_rect(
        mouse_pos, white2_pos, white2_size
    );

    // Determine colours
    u32 blue_color = touching ? 0xff0000 : 0x0800ff;
    u32 white_color = hovering ? 0xff0000 : 0xffffff;
    u32 white2_color = hovering2 ? 0xff0000 : 0xffffff;

    if (mouse_down(left)) {
        blue_color = 0x080000;
    }

    // Render objects
    draw_rect(30, 30, 10, 10, white_color);
    draw_rect(-20, 20, 8, 8, white2_color);

    draw_rect(player_pos_x, player_pos_y, 5, 5, blue_color);

    draw_rect(mouse.x, mouse.y, 1, 1, 0x00ff00);
}