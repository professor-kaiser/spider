#ifndef __SPIDER_LAYER__
#define __SPIDER_LAYER__

#include <functional>
#include <vector>

namespace spider::layer
{
	template<typename T>
	concept Numeric = std::is_arithmetic_v<T>;

	template <typename __Matrix, typename __Vector, Numeric __Numeric>
	class __GenericGNN
	{
	public:
		using __Func1D = std::function<__Numeric (__Numeric)>;
		using __FuncND = std::function<__Numeric (const std::vector<__Numeric>&)>;

	protected:
		__Matrix _W, _dW;
		__Vector _b, _db;
		unsigned int _in_dim;
		unsigned int _out_dim;
		__Func1D _init;

	public:
		__GenericGNN(unsigned int i, unsigned int o, __Func1D init)
		: _in_dim(i), _out_dim(o), _init(init)
		{
		}

		virtual __Matrix forward(const __Matrix& H, const __Matrix& A) = 0;
		virtual __Matrix backward(const __Matrix& dH_out, __Numeric l2_lambda) = 0;
		virtual void update(__Numeric lr) = 0;
		virtual ~__GenericGNN() = default;
	};
}

#endif