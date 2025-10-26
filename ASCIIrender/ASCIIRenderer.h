#pragma once

#include <typeindex>
#include <functional>
#include <vector>
#include <array>
#include <thread>
#include <mutex>
#include <chrono>

const std::string spec_str = "\033[H\0";
const size_t spec_len = spec_str.length();
const std::string endl_str = "\n";
const size_t endl_len = endl_str.length();

const size_t priority_levels = 3;
const uint64_t ups = 1000000000; // unit (nanosecond) per second

class ASCIIRenderer;

typedef void(RenderFunc)(char* buff, ASCIIRenderer& r);

class ASCIIRenderer {
public:
	ASCIIRenderer(uint32_t SIZE_X, uint32_t SIZE_Y);
	~ASCIIRenderer();

	ASCIIRenderer(const ASCIIRenderer&) = delete;
	ASCIIRenderer& operator=(const ASCIIRenderer&) = delete;

	void push_r_func(RenderFunc r_func, size_t priority_level);
	void set_size(uint32_t SIZE_X, uint32_t SIZE_Y);
	void set_fps(float fps);

	float get_size_x();
	float get_size_y();
	float get_time();
	float get_dt();
	uint64_t get_frame_num();

	void run();
	void stop();

private:
	float target_fps = 30.f, f_time = 0.0, f_dt = 0.f;
	std::chrono::high_resolution_clock::duration time, dt;
	uint64_t frame_num = 0;
	bool is_run = false;

	char* begin = nullptr, * spec = nullptr;
	std::vector<char*> column;
	uint32_t size_x, size_y;
	size_t len = 0;

	std::mutex mu_buffer, mu_time, mu_func;

	std::thread thr;
	std::array<std::vector<std::function<RenderFunc>>, priority_levels> r_funcs;

	void main_cycle();

	void display();
	void render();
	void wait_until(std::chrono::high_resolution_clock::time_point t2);

	void realloc();
};
