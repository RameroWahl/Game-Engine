internal void 
clear_screen(u32 color) {
	u32* pixel = (u32*)render_state.memory;
	for (int y = 0; y < render_state.height; y++) {
		for (int x = 0; x < render_state.width; x++) {
			*pixel++ = color;
		}
	}
}

internal void 
draw_rect_in_pixels(int x0, int y0, int x1, int y1, u32 color) {
	
	x0 = clamp(0, x0, render_state.width);
	x1 = clamp(0, x1, render_state.width);
	y0 = clamp(0, y0, render_state.height);
	y1 = clamp(0, y1, render_state.height);

	for (int y = y0; y < y1; y++) {
		u32* pixel = (u32*)render_state.memory + x0 + y*render_state.width;
		for (int x = x0; x < x1; x++) {
			*pixel++ = color;
		}
	}
}

internal void
draw_rect(float x, float y, float half_x, float half_y, u32 color) {

	Vec2 position = game_to_framebuffer(x, y);
	Vec2 dimensions = scale_dimensions(half_x, half_y);

	draw_rect_in_pixels(
		position.x - dimensions.x,
		position.y - dimensions.y,
		position.x + dimensions.x,
		position.y + dimensions.y,
		color
	);
}