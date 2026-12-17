#include "pch\pch.h"
#include "SurfacePlane.h"

SurfacePlane::SurfacePlane(Resource<Surface>& surface) :
	surface_{ surface }
{
}

void SurfacePlane::SetHeight(const Vec2Int _position, const float _height)
{
}

float SurfacePlane::GetHeight(const Vec2Int _position)
{
    return 0.0f;
}

void SurfacePlane::Regenerate()
{

}
