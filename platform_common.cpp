struct Button_State {
	bool is_down;
	bool changed;
};

struct Mouse {
	int x;
	int y;
	Button_State left;
	Button_State right;
};

enum
{
	BUTTON_DOWN,
	BUTTON_UP,
	BUTTON_LEFT,
	BUTTON_RIGHT,

	BUTTON_COUNT,
};

struct Input {
	Button_State buttons[BUTTON_COUNT];
	Mouse mouse;
};