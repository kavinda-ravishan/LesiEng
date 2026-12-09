#pragma once

class Graphics final {
public:
    Graphics(const int width, const int height, void* window_handle);
    ~Graphics();

    Graphics(const Graphics&) = delete;
    Graphics(Graphics&&) = delete;
    Graphics& operator=(const Graphics&) = delete;
    Graphics& operator=(Graphics&&) = delete;

private:

};
