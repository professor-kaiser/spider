namespace spider::layer
{
	template <Numeric __Numeric>
	EigenGCN<__Numeric>::EigenGCN(unsigned int i, unsigned int o,
		std::unique_ptr<spider::math::__GenericActivationStrategy<__EigenMatrix>>&& activation,
		__EigenGNN::__Func1D init, 
		bool need_normalization)
	: __EigenGNN(i, o, init), 
	  __IsActivable<__EigenMatrix>(std::move(activation)), 
	  _need_normalization(need_normalization)
	{
		__Numeric scale = init(i + o);
		_W = __EigenMatrix::Random(i, o) * scale;
		_b = __EigenVector::Zero(o);
		_dW = __EigenMatrix::Zero(i, o);
		_db = __EigenVector::Zero(o);

		using namespace spider::reflect;
		//Meta.reflect("hello", &EigenGCN<__Numeric>::hello);
		Meta.reflect("backward", &EigenGCN<__Numeric>::backward);
	}

	template <Numeric __Numeric>
	typename EigenGCN<__Numeric>::__EigenMatrix EigenGCN<__Numeric>::forward(
		const __EigenMatrix& H, 
		const __EigenMatrix& A)
	{
		const __EigenMatrix& A_norm = _need_normalization ? normalize(A) : A;

		_cache.H_agg = A_norm * H;
		_cache.Z = (_cache.H_agg * _W).rowwise() + _b.transpose();
		_cache.A = A_norm;

		__EigenMatrix H_out = _activation->apply(_cache.Z);
		return H_out;
	}

	template <Numeric __Numeric>
	typename EigenGCN<__Numeric>::__EigenMatrix EigenGCN<__Numeric>::backward(
		const __EigenMatrix& dH_out, 
		__Numeric l2_lambda)
	{
		// ∂L/∂Z
		__EigenMatrix dZ = dH_out.cwiseProduct(_activation->derivative(_cache.Z));

   		// ∂L/∂W
		_dW = _cache.H_agg.transpose() * dZ;

		if(l2_lambda > static_cast<__Numeric>(0.0))
		{
			_dW += l2_lambda * _W;
		}

		// sum over columns
		_db = dZ.colwise().sum();

		// ∂L/∂H_agg
		__EigenMatrix dH_agg = dZ * _W.transpose();

		// ∂L/∂H
		__EigenMatrix dH = _cache.A.transpose() * dH_agg;

		return dH;
	}

	template <Numeric __Numeric>
	void EigenGCN<__Numeric>::update(__Numeric lr)
	{
		_W -= lr * _dW;
		_b -= lr * _db;
	}
} 
