namespace spider
{
namespace data
{
	template <typename __Numeric>
	EigenUndirectedAdjacencyNormalizerStrategy<__Numeric>::EigenUndirectedAdjacencyNormalizerStrategy()
	{
	}

	template <typename __Numeric>
	typename EigenUndirectedAdjacencyNormalizerStrategy<__Numeric>::__EigenMatrix 
	EigenUndirectedAdjacencyNormalizerStrategy<__Numeric>::execute(const __EigenMatrix& A)
	{
		int N = A.rows();

		// Â = A + I
		__EigenMatrix A_hat = A + __EigenMatrix::Identity(N, N);
		__EigenVector degrees = A_hat.rowwise().sum();

		__EigenMatrix D_inv_sqrt = degrees.array().sqrt().inverse();

		// @algo A_norm = D^(-1/2) * Â * D^(-1/2)
		__EigenMatrix A_norm = D_inv_sqrt.asDiagonal() * A_hat * D_inv_sqrt.asDiagonal();

		return A_norm;
	}
} // data
} // spider