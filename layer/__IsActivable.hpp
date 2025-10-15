 #ifndef __SPIDER_LAYER_IS_ACTIVABLE__
#define __SPIDER_LAYER_IS_ACTIVABLE__

#include "../math/__GenericActivationStrategy.hpp"
#include <memory>

namespace spider
{
namespace layer
{
	template <typename __Container>
	class __IsActivable
	{
	protected:
		std::unique_ptr<spider::math::__GenericActivationStrategy<__Container>> _activation;

	public:
		__IsActivable(std::unique_ptr<spider::math::__GenericActivationStrategy<__Container>>&& activation)
		: _activation(std::move(activation))
		{
		}

		virtual ~__IsActivable() = default;
	};
}
}

#endif