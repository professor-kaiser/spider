#ifndef __PROPERTY__
#define __PROPERTY__

#include <string>

namespace epic::reflect
{
	template<typename T>
	class Property 
	{
	private:
	    T value;

	public:
	    Property() = default;
	    Property(const T& v) : value(v) {}

	    const T& get() const { return value; }
	    void set(const T& v) { value = v; }

	    operator T() const { return value; }
	    Property& operator=(const T& v) 
	    { 
	        set(v); 
	        return *this; 
	    }
	};

	template<typename T>
	std::ostream& operator<<(std::ostream& os, const Property<T>& prop) 
	{
	    return os << prop.get();
	}
}

#endif