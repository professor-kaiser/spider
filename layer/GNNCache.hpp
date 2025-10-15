#ifndef __SPIDER_LAYER_CACHE__
#define __SPIDER_LAYER_CACHE__

namespace spider::layer
{
	template<typename __Matrix>
	struct GNNCache
	{
		__Matrix H_agg;
		__Matrix A;
		__Matrix Z;
	};
}

#endif