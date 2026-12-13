#pragma once
#include <Game/Game.h>

using ContentChangedCallback = std::function<void(std::string_view)>;
using CursorChangedCallback = std::function<void(uint32_t)>;
using CallbackId = uint64_t;
