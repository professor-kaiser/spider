#ifndef __SPIDER_MATH_GENERIC_ACTIVATION__
#define __SPIDER_MATH_GENERIC_ACTIVATION__

namespace spider::math
{
	template <typename __Container>
	class __GenericActivationStrategy
	{
	public:
		virtual __Container apply(const __Container&) = 0;
		virtual __Container derivative(const __Container&) = 0;
		virtual ~__GenericActivationStrategy() = default;	
	};
}

#endif