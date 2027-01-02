#include "CatmullRom.h"
#include <iostream>

CatmullRom::CatmullRom()
: Curve()
{

}

CatmullRom::~CatmullRom()
{
}

void CatmullRom::_on_way_point_added()
{
	if(_way_points.size() < 4)
	{
		return;
	}

	int new_control_point_index=static_cast<int>(_way_points.size()) - 1;
	int pt=new_control_point_index - 2;

	const Vector& P0 = _way_points[pt - 1];
	const Vector& P1 = _way_points[pt];
	const Vector& P2 = _way_points[pt + 1];
	const Vector& P3 = _way_points[pt + 2];

	const Vector c3(
		0.5 * (-P0.x + 3.0 * P1.x - 3.0 * P2.x + P3.x),
		0.5 * (-P0.y + 3.0 * P1.y - 3.0 * P2.y + P3.y),
		0.5 * (-P0.z + 3.0 * P1.z - 3.0 * P2.z + P3.z));
	const Vector c2(
		0.5 * (2.0 * P0.x - 5.0 * P1.x + 4.0 * P2.x - P3.x),
		0.5 * (2.0 * P0.y - 5.0 * P1.y + 4.0 * P2.y - P3.y),
		0.5 * (2.0 * P0.z - 5.0 * P1.z + 4.0 * P2.z - P3.z));
	const Vector c1(
		0.5 * (-P0.x + P2.x),
		0.5 * (-P0.y + P2.y),
		0.5 * (-P0.z + P2.z));

	append_cubic_segment(P1, c1, c2, c3);
}

Vector CatmullRom::interpolate(double u, const Vector& P0, const Vector& P1, const Vector& P2, const Vector& P3)
{
	const double u2 = u * u;
	const double u3 = u2 * u;
	const double b0 = 0.5 * (-u3 + 2.0 * u2 - u);
	const double b1 = 0.5 * (3.0 * u3 - 5.0 * u2 + 2.0);
	const double b2 = 0.5 * (-3.0 * u3 + 4.0 * u2 + u);
	const double b3 = 0.5 * (u3 - u2);

	return Vector(
		b0 * P0.x + b1 * P1.x + b2 * P2.x + b3 * P3.x,
		b0 * P0.y + b1 * P1.y + b2 * P2.y + b3 * P3.y,
		b0 * P0.z + b1 * P1.z + b2 * P2.z + b3 * P3.z);
}

