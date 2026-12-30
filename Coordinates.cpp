struct Vec2 {
    float x;
    float y;
};

global_variable float render_scale = 0.01f;

internal Vec2
game_to_framebuffer(float x, float y) {
    Vec2 result;
    result.x = x * render_state.width * render_scale + render_state.width / 2.f;
    result.y = y * render_state.height * render_scale + render_state.height / 2.f;
    return result;
}

internal Vec2
screen_to_game(float x, float y) {
    Vec2 result;
    result.x = (x - render_state.width / 2.f) / (render_state.width * render_scale);
    result.y = (render_state.height - 1 - y - render_state.height / 2.f) / (render_state.height * render_scale);
    return result;
}

internal Vec2
scale_dimensions(float half_x, float half_y) {
    Vec2 result;
    result.x = half_x * render_state.height * render_scale;
    result.y = half_y * render_state.height * render_scale;
    return result;
}