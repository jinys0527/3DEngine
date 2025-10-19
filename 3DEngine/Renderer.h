#pragma once

#include "Device.h"
#include "Shader.h"
#include "Texture.h"
#include "Buffer.h"

using ShaderMap		= std::unordered_map<std::string, std::unique_ptr<Shader>>;
using TextureMap	= std::unordered_map<std::string, std::unique_ptr<Texture>>;
using BufferMap		= std::unordered_map<std::string, std::unique_ptr<Buffer>>;
using BufferTypeMap = std::unordered_map<BufferType, BufferMap>;

class Renderer
{
public:
	Renderer(HWND hwnd);
	~Renderer();
private:
	Device*						   m_Device;
	ShaderMap					   m_Shaders;
	TextureMap					   m_Textures;
	BufferTypeMap				   m_Buffers;
	ComPtr<IDXGISwapChain>		   m_SwapChain;
	ComPtr<ID3D11RenderTargetView> m_RTV;
	ComPtr<ID3D11DepthStencilView> m_DSV;
};

