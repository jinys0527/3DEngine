#include "pch.h"
#include "Renderer.h"

Renderer::Renderer(HWND hwnd)
{
	m_Device->Create(hwnd);
}

Renderer::~Renderer()
{
}
