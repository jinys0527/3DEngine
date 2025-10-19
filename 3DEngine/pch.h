#pragma once

#include <Windows.h>
#include <iostream>

#include <memory>
#include <chrono>

#include <wrl.h>
using namespace Microsoft::WRL;


// DirectX
#include <d3d11.h>
#pragma comment(lib, "d3d11")


// DirectX Math
#include <DirectXMath.h>
using namespace DirectX;


// DirectX Graphics Infrastructure
#include <dxgi1_4.h>
#include <dxgi1_6.h>
#pragma comment(lib, "dxgi")

#include <unordered_map>
#include <string>