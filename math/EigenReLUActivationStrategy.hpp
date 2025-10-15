#ifndef __SPIDER_MATH_EIGEN_RELU_ACTIVATION__
#define __SPIDER_MATH_EIGEN_RELU_ACTIVATION__

#include "__GenericActivationStrategy.hpp"

namespace spider
{

namespace layer
{
	template <Numeric __Numeric>
	class EigenGCN;
}

namespace math
{
	template <typename __Numeric>
	class EigenReLUActivationStrategy 
	: public __GenericActivationStrategy<typename spider::layer::EigenGCN<__Numeric>::__EigenMatrix>
	{
		using __EigenMatrix = spider::layer::EigenGCN<__Numeric>::__EigenMatrix;

	public:
		__EigenMatrix apply(const __EigenMatrix& matrix) override;
		__EigenMatrix derivative(const __EigenMatrix& matrix) override;
	};
}
}

#include "EigenReLUActivationStrategy.tpp"

#endif