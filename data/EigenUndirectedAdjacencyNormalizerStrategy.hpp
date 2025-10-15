#ifndef __SPIDER_EIGEN_ADJACENCY_NORMALIZER_STRATEGY__
#define __SPIDER_EIGEN_ADJACENCY_NORMALIZER_STRATEGY__

#include "NormalizerStrategy.hpp"

namespace spider
{

namespace layer
{
	template <Numeric __Numeric>
	class EigenGCN;
}

namespace data
{
	template <typename __Numeric>
	class EigenUndirectedAdjacencyNormalizerStrategy 
	: public NormalizerStrategy<Eigen::Matrix<__Numeric, Eigen::Dynamic, Eigen::Dynamic>, __Numeric>
	{
	private:
		using __EigenMatrix = spider::layer::EigenGCN<__Numeric>::__EigenMatrix;
		using __EigenVector = spider::layer::EigenGCN<__Numeric>::__EigenVector;

	public:
		EigenUndirectedAdjacencyNormalizerStrategy();
		__EigenMatrix execute(const __EigenMatrix& matrix) override;
	};
} // data
} // spider

#include "EigenUndirectedAdjacencyNormalizerStrategy.tpp"

#endif