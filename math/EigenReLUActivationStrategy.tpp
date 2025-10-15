namespace spider
{
namespace math
{
	template <typename __Numeric>
	typename EigenReLUActivationStrategy<__Numeric>::__EigenMatrix 
	EigenReLUActivationStrategy<__Numeric>::apply(const __EigenMatrix& matrix)
	{
		return matrix.cwiseMax(static_cast<__Numeric>(0.0));
	}

	template <typename __Numeric>
	typename EigenReLUActivationStrategy<__Numeric>::__EigenMatrix 
	EigenReLUActivationStrategy<__Numeric>::derivative(const __EigenMatrix& matrix)
	{
		return (matrix.array() > 0).template cast<__Numeric>();
	}
}
}