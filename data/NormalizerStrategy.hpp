#ifndef __SPIDER_NORMALIZER_STRATEGY__
#define __SPIDER_NORMALIZER_STRATEGY__

namespace spider::data
{
	template <typename __Container, typename __Numeric>
	class NormalizerStrategy
	{
	public:
		virtual __Container execute(const __Container& container) = 0;
		virtual ~NormalizerStrategy() = default;
	};
}

#endif