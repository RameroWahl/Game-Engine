internal bool
point_in_rect(Vec2 point, Vec2 center, Vec2 half_size) {
    
    return (
        point.x >= center.x - half_size.x &&
        point.x <= center.x + half_size.x &&
        point.y >= center.y - half_size.y &&
        point.y <= center.y + half_size.y
        );
};

internal bool
rect_collision(Vec2 center_a, Vec2 half_a, Vec2 center_b, Vec2 half_b) {

    return (
        center_a.x + half_a.x >= center_b.x - half_b.x &&
        center_a.x - half_a.x <= center_b.x + half_b.x &&
        center_a.y + half_a.y >= center_b.y - half_b.y &&
        center_a.y - half_a.y <= center_b.y + half_b.y
        );
};