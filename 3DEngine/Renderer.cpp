#include "pch.h"
#include "Renderer.h"

Renderer::Renderer(Device* device, HWND hwnd, UINT width, UINT height, bool bFullScreen, bool bVSync, DWORD dwAA, DWORD dwAF) : m_Device(device), m_Width(width), m_Height(height), m_bFullScreen(bFullScreen), m_bVSync(bVSync), m_dwAA(dwAA), m_dwAF(dwAF)
{
	HRESULT hr = CreateDXGIFactory(IID_PPV_ARGS(&m_Factory));
	if (FAILED(hr))
	{
		std::cout << "DXGIFactory Create 실패" << std::endl;
	}

	hr = CreateSwapChainAndViews(hwnd);
	if (FAILED(hr))
	{
		std::cout << "SwapChainAndViews Create 실패" << std::endl;
	}

	SetViewport();
}

Renderer::~Renderer()
{
}

void Renderer::Resize(UINT width, UINT height, bool bFullScreen)
{
	m_Width = width;
	m_Height = height;
	m_bFullScreen = bFullScreen;

	m_RTV.Reset();
	m_DSV.Reset();

	DXGI_SWAP_CHAIN_DESC swapchainDesc = {};
	m_SwapChain->GetDesc(&swapchainDesc);

	m_SwapChain->SetFullscreenState(bFullScreen, nullptr);

	HRESULT hr = m_SwapChain->ResizeBuffers(swapchainDesc.BufferCount, width, height, swapchainDesc.BufferDesc.Format, swapchainDesc.Flags);
	if (FAILED(hr))
	{
		std::cout << "ResizeBuffers 실패" << std::endl;
		return;
	}

	CreateRenderTargetView();

	CreateDepthStencilView();

	SetViewport();
}

HRESULT Renderer::CreateSwapChainAndViews(HWND hwnd)
{
	HRESULT hr = CreateSwapChain(hwnd);
	if (FAILED(hr))
	{
		std::cout << "SwapChain Create 실패" << std::endl;
		return hr;
	}
	hr = CreateRenderTargetView();
	if (FAILED(hr))
	{
		std::cout << "RenderTargetView Create 실패" << std::endl;
		return hr;
	}
	hr = CreateDepthStencilView();
	if (FAILED(hr))
	{
		std::cout << "DepthStencilView Create 실패" << std::endl;
		return hr;
	}

	return S_OK;
}

HRESULT Renderer::CreateSwapChain(HWND hwnd)
{
	HRESULT hr = S_OK;

	DXGI_SWAP_CHAIN_DESC sd = {};
	sd.Windowed				= !m_bFullScreen;
	sd.OutputWindow			= hwnd;
	sd.BufferCount			= 1;
	sd.BufferDesc.Width		= m_Width;
	sd.BufferDesc.Height	= m_Height;
	sd.BufferDesc.Format	= DXGI_FORMAT_R8G8B8A8_UNORM;
	sd.BufferDesc.RefreshRate.Numerator = m_bVSync ? 60 : 0;
	sd.BufferDesc.RefreshRate.Denominator = 1;
	sd.BufferUsage		    = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	sd.SwapEffect		    = DXGI_SWAP_EFFECT_DISCARD;
	sd.SampleDesc.Count     = m_dwAA;
	sd.SampleDesc.Quality   = 0;

	hr = m_Factory->CreateSwapChain(m_Device->GetDevice().Get(), &sd, m_SwapChain.GetAddressOf());

	return hr;
}

HRESULT Renderer::CreateRenderTargetView()
{
	HRESULT hr = S_OK;

	ComPtr<ID3D11Texture2D> backBuffer;
	hr = m_SwapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
	if (FAILED(hr))
	{
		std::cout << "GetBackBuffer 실패" << std::endl;
		return hr;
	}

	hr = m_Device->GetDevice()->CreateRenderTargetView(backBuffer.Get(), nullptr, &m_RTV);
	if (FAILED(hr))
	{
		std::cout << "RenderTargetView 생성 실패" << std::endl;
		return hr;
	}

	return hr;
}

HRESULT Renderer::CreateDepthStencilView()
{
	HRESULT hr = S_OK;

	D3D11_TEXTURE2D_DESC depthDesc = {};
	depthDesc.Width				 = m_Width;
	depthDesc.Height			 = m_Height;
	depthDesc.MipLevels			 = 1;
	depthDesc.ArraySize			 = 1;
	depthDesc.Format			 = DXGI_FORMAT_D32_FLOAT;
	depthDesc.SampleDesc.Count   = m_dwAA;
	depthDesc.SampleDesc.Quality = 0;
	depthDesc.Usage				 = D3D11_USAGE_DEFAULT;
	depthDesc.BindFlags			 = D3D11_BIND_DEPTH_STENCIL;
	depthDesc.CPUAccessFlags	 = 0;
	depthDesc.MiscFlags			 = 0;

	hr = m_Device->GetDevice()->CreateTexture2D(&depthDesc, NULL, m_DS.GetAddressOf());
	if (FAILED(hr))
	{
		std::cout << "DepthStencil 생성 실패" << std::endl;
		return hr;
	}

	D3D11_DEPTH_STENCIL_VIEW_DESC dd = {};
	dd.Format			  = depthDesc.Format;
	dd.ViewDimension	  = D3D11_DSV_DIMENSION_TEXTURE2DMS;
	dd.Texture2D.MipSlice = 0;

	hr = m_Device->GetDevice()->CreateDepthStencilView(m_DS.Get(), &dd, m_DSV.GetAddressOf());

	return hr;
}

void Renderer::SetViewport()
{
	m_Viewport.TopLeftX = 0.0f;
	m_Viewport.TopLeftY = 0.0f;
	m_Viewport.Width    = static_cast<float>(m_Width);
	m_Viewport.Height   = static_cast<float>(m_Height);
	m_Viewport.MinDepth = 0.0f;
	m_Viewport.MaxDepth = 1.0f;

	m_Device->GetDC()->RSSetViewports(1, &m_Viewport);
}
