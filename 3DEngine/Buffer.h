#pragma once

enum class BufferType
{
	Vertex,
	Index,
	Constant
};

class Buffer
{
public:
	virtual ~Buffer() = default;
private:
	ID3D11Buffer* m_Buffer;
};

