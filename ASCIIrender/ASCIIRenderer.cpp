#include "pch.h"
#include "ASCIIRenderer.h"

ASCIIRenderer::ASCIIRenderer(uint32_t SIZE_X, uint32_t SIZE_Y) :
	size_x(SIZE_X), size_y(SIZE_Y)
{
	realloc();
}

ASCIIRenderer::~ASCIIRenderer()
{
	stop();
	if (begin != nullptr)
		delete[] begin;
}

void ASCIIRenderer::push_r_func(RenderFunc r_func, size_t priority_level)
{
	std::lock_guard<std::mutex> mu_lock(mu_func);
	r_funcs[priority_level].push_back(r_func);
}
	
void ASCIIRenderer::run()
{
	if (is_run) return;
	is_run = true;
	thr = std::thread(&ASCIIRenderer::main_cycle, this);
}

void ASCIIRenderer::stop()
{
	is_run = false;
	if (thr.joinable()) thr.join();
}

void ASCIIRenderer::set_fps(float fps)
{
	std::lock_guard<std::mutex> mu_lock(mu_time);
	target_fps = fps;
	dt = std::chrono::high_resolution_clock::duration(ups / (int)fps);
	f_dt = (float)dt.count() / (float)ups;
}

float ASCIIRenderer::get_size_x()
{
	return size_x;
}

float ASCIIRenderer::get_size_y()
{
	return size_y;
}

float ASCIIRenderer::get_time()
{
	return f_time;
}

float ASCIIRenderer::get_dt()
{
	return f_dt;
}

uint64_t ASCIIRenderer::get_frame_num()
{
	return frame_num;
}

void ASCIIRenderer::display()
{
	std::lock_guard<std::mutex> mu_lock(mu_buffer);
	fputs(begin, stdout);
}

void ASCIIRenderer::main_cycle()
{
	auto t1 = std::chrono::high_resolution_clock::now();
	auto t2 = t1;
	while (is_run) {
		time = t2 - t1;
		f_time = (float)time.count() / (float)ups;
		render();
		display();
		frame_num += 1;

		mu_time.lock();
		t2 += dt;
		wait_until(t2);
		mu_time.unlock();
	}
}

void ASCIIRenderer::render()
{
	std::lock_guard<std::mutex> mu_lock1(mu_func);
	std::lock_guard<std::mutex> mu_lock2(mu_buffer);
	for (const auto& i : r_funcs)
		for (const auto& j : i)
			j(begin, *this);
}

void ASCIIRenderer::wait_until(std::chrono::high_resolution_clock::time_point t2)
{
	while (std::chrono::high_resolution_clock::now() < t2)
		std::this_thread::yield();
}

void ASCIIRenderer::set_size(uint32_t SIZE_X, uint32_t SIZE_Y)
{
	mu_buffer.lock();
	size_x = SIZE_X; size_y = SIZE_Y;
	mu_buffer.unlock();
	realloc();
}

void ASCIIRenderer::realloc()
{
	std::lock_guard<std::mutex> mu_lock(mu_buffer);
	if (begin != nullptr)
		delete[] begin;
	len = (size_x + endl_len) * size_y + spec_len;
	begin = new char[len];
	spec = begin + len - spec_len;
	for (size_t i = 0; i < spec_len; i++)
		spec[i] = spec_str[i];

	column.resize(size_x);
	for (size_t i = 0; i < size_x; i++)
}
