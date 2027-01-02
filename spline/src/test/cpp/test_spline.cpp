#include "../../main/cpp/BSpline.h"
#include "../../main/cpp/Bezier.h"
#include "../../main/cpp/CatmullRom.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

namespace {

int g_failures = 0;

void check_true(bool cond, const char* msg)
{
	if(!cond)
	{
		std::fprintf(stderr, "FAIL: %s\n", msg);
		++g_failures;
	}
}

void check_near(double actual, double expected, double tol, const char* msg)
{
	if(std::isnan(actual) || std::fabs(actual - expected) > tol)
	{
		std::fprintf(stderr, "FAIL: %s (actual=%.17g expected=%.17g diff=%.3e tol=%.3e)\n",
			msg, actual, expected, std::fabs(actual - expected), tol);
		++g_failures;
	}
}

void check_vec_near(const Vector& a, const Vector& b, double tol, const char* msg)
{
	check_near(a.x, b.x, tol, msg);
	check_near(a.y, b.y, tol, msg);
	check_near(a.z, b.z, tol, msg);
}

Vector ref_bspline(double u, const Vector& p0, const Vector& p1, const Vector& p2, const Vector& p3)
{
	const double u2 = u * u;
	const double u3 = u2 * u;
	Vector pt;
	pt = u3 * ((-1.0) * p0 + 3.0 * p1 - 3.0 * p2 + p3) / 6.0;
	pt += u2 * (3.0 * p0 - 6.0 * p1 + 3.0 * p2) / 6.0;
	pt += u * ((-3.0) * p0 + 3.0 * p2) / 6.0;
	pt += (p0 + 4.0 * p1 + p2) / 6.0;
	return pt;
}

Vector ref_bezier(double u, const Vector& p0, const Vector& p1, const Vector& p2, const Vector& p3)
{
	const double u2 = u * u;
	const double u3 = u2 * u;
	Vector pt;
	pt = u3 * ((-1.0) * p0 + 3.0 * p1 - 3.0 * p2 + p3);
	pt += u2 * (3.0 * p0 - 6.0 * p1 + 3.0 * p2);
	pt += u * ((-3.0) * p0 + 3.0 * p1);
	pt += p0;
	return pt;
}

Vector ref_catmullrom(double u, const Vector& p0, const Vector& p1, const Vector& p2, const Vector& p3)
{
	const double u2 = u * u;
	const double u3 = u2 * u;
	Vector pt;
	pt = u3 * ((-1.0) * p0 + 3.0 * p1 - 3.0 * p2 + p3) / 2.0;
	pt += u2 * (2.0 * p0 - 5.0 * p1 + 4.0 * p2 - p3) / 2.0;
	pt += u * ((-1.0) * p0 + p2) / 2.0;
	pt += p1;
	return pt;
}

class BSplineProbe : public BSpline
{
public:
	Vector eval(double u, const Vector& p0, const Vector& p1, const Vector& p2, const Vector& p3)
	{
		return interpolate(u, p0, p1, p2, p3);
	}
};

class BezierProbe : public Bezier
{
public:
	Vector eval(double u, const Vector& p0, const Vector& p1, const Vector& p2, const Vector& p3)
	{
		return interpolate(u, p0, p1, p2, p3);
	}
};

class CatmullRomProbe : public CatmullRom
{
public:
	Vector eval(double u, const Vector& p0, const Vector& p1, const Vector& p2, const Vector& p3)
	{
		return interpolate(u, p0, p1, p2, p3);
	}
};

void test_interpolate_direct()
{
	const Vector p0(1.25, -2.5, 0.75);
	const Vector p1(3.5, 1.0, -1.25);
	const Vector p2(-0.5, 4.25, 2.5);
	const Vector p3(5.0, -3.75, 1.5);
	const double us[] = {0.0, 0.125, 1.0 / 3.0, 0.5, 0.75, 1.0, -0.25, 1.25};

	BSplineProbe bs;
	BezierProbe bz;
	CatmullRomProbe cr;

	for(size_t i = 0; i < sizeof(us) / sizeof(us[0]); ++i)
	{
		const double u = us[i];
		check_vec_near(bs.eval(u, p0, p1, p2, p3), ref_bspline(u, p0, p1, p2, p3), 1e-13, "BSpline::interpolate");
		check_vec_near(bz.eval(u, p0, p1, p2, p3), ref_bezier(u, p0, p1, p2, p3), 1e-13, "Bezier::interpolate");
		check_vec_near(cr.eval(u, p0, p1, p2, p3), ref_catmullrom(u, p0, p1, p2, p3), 1e-13, "CatmullRom::interpolate");
	}
}

void test_curves_and_edges()
{
	std::vector<Vector> pts;
	for(int i = 0; i < 12; ++i)
	{
		double t = static_cast<double>(i);
		pts.push_back(Vector(1.5 * t + std::sin(t), -0.5 * t + std::cos(t), 0.25 * t * t));
	}

	const int step_cases[] = {1, 4, 49, 100};
	for(size_t si = 0; si < sizeof(step_cases) / sizeof(step_cases[0]); ++si)
	{
		const int steps = step_cases[si];

		// BSpline
		{
			BSpline c;
			c.set_steps(steps);
			for(size_t i = 0; i < pts.size(); ++i) c.add_way_point(pts[i]);
			const int expected_nodes = (static_cast<int>(pts.size()) - 3) * (steps + 1);
			check_true(c.node_count() == expected_nodes, "BSpline node_count");

			double dist = 0.0;
			Vector prev;
			int idx = 0;
			for(size_t wp = 3; wp < pts.size(); ++wp)
			{
				for(int k = 0; k <= steps; ++k)
				{
					double u = static_cast<double>(k) / static_cast<double>(steps);
					Vector exp_p = ref_bspline(u, pts[wp - 3], pts[wp - 2], pts[wp - 1], pts[wp]);
					if(idx > 0) dist += (exp_p - prev).length();
					check_vec_near(c.node(idx), exp_p, 1e-12, "BSpline node");
					check_near(c.length_from_starting_point(idx), dist, 1e-11, "BSpline distance");
					prev = exp_p;
					++idx;
				}
			}
			check_near(c.total_length(), dist, 1e-11, "BSpline total_length");
		}

		// Bezier (exercises both idx == 3 and reflected point4 for odd idx >= 5, skipping even idx)
		{
			Bezier c;
			c.set_steps(steps);
			for(size_t i = 0; i < pts.size(); ++i) c.add_way_point(pts[i]);
			const int expected_segments = 1 + (static_cast<int>(pts.size()) - 4) / 2;
			check_true(c.node_count() == expected_segments * (steps + 1), "Bezier node_count");

			double dist = 0.0;
			Vector prev;
			int idx = 0;
			for(size_t wp = 3; wp < pts.size(); ++wp)
			{
				if(wp > 3 && (wp % 2 == 0)) continue;
				Vector p0 = (wp == 3) ? pts[0] : pts[wp - 2];
				Vector p1 = (wp == 3) ? pts[1] : (2.0 * pts[wp - 2] - pts[wp - 3]);
				Vector p2 = (wp == 3) ? pts[2] : pts[wp - 1];
				Vector p3 = (wp == 3) ? pts[3] : pts[wp];
				for(int k = 0; k <= steps; ++k)
				{
					double u = static_cast<double>(k) / static_cast<double>(steps);
					Vector exp_p = ref_bezier(u, p0, p1, p2, p3);
					if(idx > 0) dist += (exp_p - prev).length();
					check_vec_near(c.node(idx), exp_p, 1e-12, "Bezier node");
					check_near(c.length_from_starting_point(idx), dist, 1e-11, "Bezier distance");
					prev = exp_p;
					++idx;
				}
			}
			check_near(c.total_length(), dist, 1e-11, "Bezier total_length");
		}

		// CatmullRom
		{
			CatmullRom c;
			c.set_steps(steps);
			for(size_t i = 0; i < pts.size(); ++i) c.add_way_point(pts[i]);
			const int expected_nodes = (static_cast<int>(pts.size()) - 3) * (steps + 1);
			check_true(c.node_count() == expected_nodes, "CatmullRom node_count");

			double dist = 0.0;
			Vector prev;
			int idx = 0;
			for(size_t wp = 3; wp < pts.size(); ++wp)
			{
				for(int k = 0; k <= steps; ++k)
				{
					double u = static_cast<double>(k) / static_cast<double>(steps);
					Vector exp_p = ref_catmullrom(u, pts[wp - 3], pts[wp - 2], pts[wp - 1], pts[wp]);
					if(idx > 0) dist += (exp_p - prev).length();
					check_vec_near(c.node(idx), exp_p, 1e-12, "CatmullRom node");
					check_near(c.length_from_starting_point(idx), dist, 1e-11, "CatmullRom distance");
					prev = exp_p;
					++idx;
				}
			}
			check_near(c.total_length(), dist, 1e-11, "CatmullRom total_length");
		}
	}

	// Edge cases: _steps < 0, _steps == 0, clear() + reuse
	{
		BSpline c;
		c.set_steps(-5);
		for(int i = 0; i < 4; ++i) c.add_way_point(pts[i]);
		check_true(c.node_count() == 0 && c.is_empty(), "negative steps yields 0 nodes");

		c.clear();
		c.set_steps(0);
		for(int i = 0; i < 4; ++i) c.add_way_point(pts[i]);
		check_true(c.node_count() == 1, "zero steps yields 1 node");
		check_true(std::isnan(c.node(0).x), "zero steps yields NaN coordinate");

		c.clear();
		c.set_steps(4);
		for(int i = 0; i < 5; ++i) c.add_way_point(pts[i]);
		check_true(c.node_count() == 10, "clear() + reuse node_count");
		check_near(c.length_from_starting_point(0), 0.0, 0.0, "clear() + reuse resets distance[0] to 0");
	}
}

} // namespace

int main()
{
	test_interpolate_direct();
	test_curves_and_edges();
	if(g_failures != 0)
	{
		std::fprintf(stderr, "FAILED with %d errors\n", g_failures);
		return 1;
	}
	std::printf("ALL SPLINE TESTS PASSED\n");
	return 0;
}
