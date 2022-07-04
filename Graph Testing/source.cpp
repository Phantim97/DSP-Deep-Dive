#include <cmath>
#include <corecrt_math_defines.h>
#include "matplotlibcpp.h"
namespace plt = matplotlibcpp;

/* Quick Ref:
Marker:
o	circle
s	square
D	diamond
d	thin diamond
p	pentagon
H	hexagon type 1
h	hexagon type 2
v	triangle down
^	triangle up
<	triangle left
>	triangle right
*	star
+	plus
x	x
.	point
,	pixel
|	vertical lines
_	horizontal lines
1	tri_down marker
2	tri_up marker
3	tri_left marker
4	tri_right marker

Line
character	line
-	solid
--	dashed
:	dotted
-.	dash-dotted

Color
b	blue
r	red
g	green
c	cyan
m	magenta
y	yellow
k	black
w	white

format: "format_string" = <marker><color><line>
plot example: plt::plot(x, "or--") //a red dashed line with o at every point
*/

static void basic_plot()
{
	plt::plot({ 1,3,2,4 });
	plt::show();
}

static void plot_and_save()
{
	//Data stage
	constexpr int n = 5000;
	std::vector<double> x(n);
	std::vector<double> y(n);
	std::vector<double> z(n);
	const std::vector<double> w(n, 2); //size n with values of 2

	for (int i = 0; i < n; i++)
	{
		x[i] = i * i;
		y[i] = sin(2 * M_PI * i / 360.0);
		z[i] = log(i);
	}

	//Set up the window size
	plt::figure_size(1200, 700);

	//Plot the x and y, auto colored
	plt::plot(x, y);

	//Plot a red dashed line from given x and y data
	plt::plot(x, w, "r--");

	//Plot a line whose name shows up as "log(x)" in the legend
	plt::named_plot("log(x)", x, z);

	//Set x axis to interval [0, 1000000]
	plt::xlim(0, 1000 * 1000);

	//Add graph title("Sample figure")
	plt::title("Sample Figure");

	//Enable legend
	plt::legend();

	//Save image file
	plt::save("./basic_graph.png");

	plt::show();
}

static void lambda_use()
{
	constexpr int n = 5000;

	std::vector<double> x(n);
	std::vector<double> y(n);

	for (int i = 0; i < n; i++)
	{
		const double t = 2 * M_PI * i / n;
		x.at(i) = 16 * sin(t) * sin(t) * sin(t);
		y.at(i) = 13 * cos(t) - 5 * cos(2 * t) - 2 * cos(3 * t) - cos(4 * t);
	}

	// plot() takes an arbitrary number of (x,y,format)-triples.
	// x must be iterable (that is, anything providing begin(x) and end(x)),
	// y must either be callable (providing operator() const) or iterable.
	plt::plot(x, y, "r-", x, [](const double d) { return 12.5 + abs(sin(d)); }, "k-");

	plt::show();
}

static void quiver_plot()
{
	std::vector<int> x;
	std::vector<int> y;
	std::vector<int> u;
	std::vector<int> v;

	for (int i = -5; i <= 5; i++) 
	{
		for (int j = -5; j <= 5; j++)
		{
			x.push_back(i);
			u.push_back(-i);
			y.push_back(j);
			v.push_back(-j);
		}
	}

	plt::quiver(x, y, u, v);
	plt::show();
}

static void three_dim_plot()
{
	std::vector<std::vector<double>> x;
	std::vector<std::vector<double>> y;
	std::vector<std::vector<double>> z;
	
	for (double i = -5; i <= 5; i += 0.25)
	{
		std::vector<double> x_row, y_row, z_row;

		for (double j = -5; j <= 5; j += 0.25)
		{
			x_row.push_back(i);
			y_row.push_back(j);
			z_row.push_back(sin(hypot(i, j)));
		}

		x.push_back(x_row);
		y.push_back(y_row);
		z.push_back(z_row);
	}

	plt::plot_surface(x, y, z);
	plt::show();
}

int main()
{
	//basic_plot();
	//plot_and_save();
	//lambda_use();
	//quiver_plot();
	three_dim_plot();
	return 0;
}