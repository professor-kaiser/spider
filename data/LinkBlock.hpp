#ifndef __SPIDER_DATA_LINK_BLOCK__
#define __SPIDER_DATA_LINK_BLOCK__

#include "../reflect/Reflectable.hpp"
#include "../layer/__GenericGNN.hpp"
#include <memory>

namespace spider::data
{
	template <typename __Container>
	class LinkBlock : public Reflectable
	{
	protected:
		__Container _input;
		__Container _grad_out;

	public:
		virtual void forward(const std::shared_ptr<__GenericGNN<__Container>>& gnn) = 0;
		virtual void backward(const std::shared_ptr<__GenericGNN<__Container>>& gnn) = 0;
		virtual ~LinkBlock() = default;
	};
}

#endif