#ifndef __SPIDER_LAYER_EIGENGCN__
#define __SPIDER_LAYER_EIGENGCN__

#include "__GenericGNN.hpp"
#include "__IsActivable.hpp"
#include "../reflect/Reflectable.hpp"
#include "../data/NormalizerStrategy.hpp"
#include "GNNCache.hpp"
#include <Eigen/Dense>
#include <memory>

namespace spider::layer
{
	template <Numeric __Numeric>
	class EigenGCN 
	: // @Extends __GenericGNN
	  public __GenericGNN<
		Eigen::Matrix<__Numeric, Eigen::Dynamic, Eigen::Dynamic>,
		Eigen::Matrix<__Numeric, Eigen::Dynamic, 1>,
		__Numeric>,

	  // @Extends __IsActivable
	  public __IsActivable<
	  	Eigen::Matrix<__Numeric, Eigen::Dynamic, Eigen::Dynamic>>,

	  // @Extends Reflectable
	  public spider::reflect::Reflectable
	{
	public:
		using __EigenMatrix = Eigen::Matrix<__Numeric, Eigen::Dynamic, Eigen::Dynamic>;
		using __EigenVector = Eigen::Matrix<__Numeric, Eigen::Dynamic, 1>;
		using __EigenGNN = __GenericGNN<
			Eigen::Matrix<__Numeric, Eigen::Dynamic, Eigen::Dynamic>,
			Eigen::Matrix<__Numeric, Eigen::Dynamic, 1>,
			__Numeric>;

	private:
		GNNCache<__EigenMatrix> _cache;
		std::unique_ptr<spider::data::NormalizerStrategy<__EigenMatrix, __Numeric>> _normalizer;
		bool _need_normalization;
		using __EigenGNN::_W;  // R^(m*n)
		using __EigenGNN::_b;  // R^(n)
		using __EigenGNN::_dW; // R^(m*n)
		using __EigenGNN::_db; // R^(n)
		using __EigenGNN::_in_dim;
		using __EigenGNN::_out_dim;
		using __EigenGNN::_init;
		using __IsActivable<__EigenMatrix>::_activation;

	public:
		EigenGCN(unsigned int i, unsigned int o,
			std::unique_ptr<spider::math::__GenericActivationStrategy<__EigenMatrix>>&& activation,
			__EigenGNN::__Func1D init, 
			bool need_normalization = true);

		__EigenMatrix forward(const __EigenMatrix& H, const __EigenMatrix& A) override;

		/**
		 * @brief Backward pass for the Graph Convolutional Layer (GCN).
		 * 
		 * Computes gradients with respect to:
		 *   - weights (W)
		 *   - bias (b)
		 *   - input features (H)
		 * 
		 * Mathematical formulation:
		 *    Z = Â * H * W + b
		 *    H_out = ReLU(Z)
		 * 
		 * Gradients:
		 *    dZ     = dH_out ⊙ σ'(Z)
		 *    dW     = H_aggᵀ * dZ + λW
		 *    db     = sum(dZ, axis=0)
		 *    dH_agg = dZ * Wᵀ
		 *    dH     = Âᵀ * dH_agg
		 *
		 * @param dH_out    Gradient of the loss w.r.t. output features.
		 * @param l2_lambda L2 regularization factor.
		 * @return Gradient of the loss w.r.t. input features.
		 */
		__EigenMatrix backward(const __EigenMatrix& dH_out, __Numeric l2_lambda) override;

		void update(__Numeric lr) override;

		inline void set_normalizer(std::unique_ptr<spider::data::NormalizerStrategy<__EigenMatrix, __Numeric>>&& normalizer)
		{
			_normalizer = std::move(normalizer);
		}

		inline __EigenMatrix normalize(const __EigenMatrix& matrix)
		{
			return _normalizer->execute(matrix);
		}

		void hello() {}
	};
}

#include "EigenGCN.tpp"

#endif