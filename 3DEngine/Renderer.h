#pragma once

#include "Device.h"
#include "Shader.h"
#include "Texture.h"
#include "Buffer.h"

using ShaderMap		= std::unordered_map<std::string, std::unique_ptr<Shader>>;
using TextureMap	= std::unordered_map<std::string, std::unique_ptr<Texture>>;
using BufferMap		= std::unordered_map<std::string, std::unique_ptr<Buffer>>;
using BufferTypeMap = std::unordered_map<BufferType, BufferMap>;
using SamplerMap    = std::unordered_map<std::string, ComPtr<ID3D11SamplerState>>;

class Renderer
{
public:
	Renderer(Device* device, HWND hwnd, UINT width = 1920, UINT height = 1080, bool bFullScreen = false, bool bVSync = true, DWORD dxAA = 4, DWORD dxAF = 8);
	~Renderer();

	void Resize(UINT width, UINT height, bool bFullScreen);
private:
	HRESULT CreateSwapChainAndViews(HWND hwnd);
	HRESULT CreateSwapChain(HWND hwnd);
	HRESULT CreateRenderTargetView();
	HRESULT CreateDepthStencilView();
	void	SetViewport();
private:
	Device*						   m_Device;
	ShaderMap					   m_Shaders;
	TextureMap					   m_Textures;
	BufferTypeMap				   m_Buffers;
	ComPtr<IDXGISwapChain>		   m_SwapChain;
	ComPtr<ID3D11RenderTargetView> m_RTV;
	ComPtr<ID3D11Texture2D>	       m_DS;
	ComPtr<ID3D11DepthStencilView> m_DSV;
	ComPtr<IDXGIFactory1>		   m_Factory;
	SamplerMap					   m_Samplers;
	UINT						   m_Width;
	UINT						   m_Height;
	bool						   m_bFullScreen;
	D3D11_VIEWPORT 				   m_Viewport;
	bool						   m_bVSync;
	DWORD						   m_dwAA;
	DWORD					       m_dwAF;
};

