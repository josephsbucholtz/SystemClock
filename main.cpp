#include <ctime>
#include <raylib.h>

#include <iostream>
#include <string>
#include <time.h>
#include <unordered_map>
#include <vector>

constexpr float scale = 0.10f;
constexpr float startX = 750.0f;
constexpr float gap = 100.0f;
constexpr float y = 650.0f;
constexpr int colonSize = 100;
constexpr int origin_year { 1900 };

struct Day 
{
  int hour{};
  int min{};
  int sec{};
};

std::vector<Texture2D> load()
{
	Texture2D zero { LoadTexture("./Numbers/0.png") };
	Texture2D one { LoadTexture("./Numbers/1.png") };
	Texture2D two { LoadTexture("./Numbers/2.png") };
	Texture2D three { LoadTexture("./Numbers/3.png") };
	Texture2D four { LoadTexture("./Numbers/4.png") };
	Texture2D five { LoadTexture("./Numbers/5.png") };
	Texture2D six { LoadTexture("./Numbers/6.png") };
	Texture2D seven { LoadTexture("./Numbers/7.png") };
	Texture2D eight { LoadTexture("./Numbers/8.png") };
	Texture2D nine { LoadTexture("./Numbers/9.png") };

	return { zero, one, two, three, four, five, six, seven, eight, nine, };
}

void drawClock(const std::vector<Texture2D>& numbers, const Day& day)
{

    float x = startX;

    auto drawDigit = [&](int digit)
    {
        const Texture2D& texture = numbers.at(digit);

        DrawTextureEx(
            texture,
            { x, y },
            0.0f,
            scale,
            WHITE
        );

        x += texture.width * (0.05f);
    };

    auto drawNumber = [&](int value)
    {
        drawDigit(value / 10);
        drawDigit(value % 10);
        x += gap; 
    };

    auto drawColon = [&]()
    {
        DrawText(":", static_cast<int>(x), static_cast<int>(y) + 35,
                 colonSize, WHITE);

        x += MeasureText(":", colonSize);
    };

    drawNumber(day.hour);
    drawColon();

    drawNumber(day.min);
    drawColon();

    drawNumber(day.sec);
}


void drawDate(struct tm *local)
{
	const std::unordered_map<int, std::string> val_to_month
	{
		{0, "January"},
		{1, "February"},
		{2, "March"},
		{3, "April"},
		{4, "May"},
		{5, "June"},
		{6, "July"},
		{7, "August"},
		{8, "September"},
		{9, "October"},
		{10, "November"},
		{11, "December"},
	};

	std::string date { val_to_month.at(local->tm_mon) };

	date += " " + 
		std::to_string(local->tm_mday) + 
		", " + 
		std::to_string((origin_year + local->tm_year));

	DrawText(date.c_str(), startX + 300, y - 100, 40, WHITE);
}


int main()
{
	SetConfigFlags(FLAG_WINDOW_MAXIMIZED | FLAG_WINDOW_RESIZABLE);
    
    InitWindow(1, 1, "System Clock");
    
	SetTargetFPS(60);

	std::vector<Texture2D> nums { load() };

	while (!WindowShouldClose())
	{
		BeginDrawing();

		ClearBackground(BLACK);

		time_t now = time(NULL);
    	struct tm *local = localtime(&now);

		Day day {local->tm_hour, local->tm_min, local->tm_sec};
		
		drawDate(local);
		drawClock(nums, day);

		EndDrawing();
	}


	CloseWindow();
	return 0;
}

