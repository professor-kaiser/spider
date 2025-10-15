#include <functional>
#include <typeinfo>
#include <format>

namespace spider
{
namespace reflect
{
	//Reflectable Reflectable::meta;

	template <typename Ret, ReflectableClass T, typename... Args>
	void 
	Reflectable::reflect(std::string key, Ret (T::*method)(Args...))
	{
		std::pair<std::type_index, std::string> pair { std::type_index {typeid(T)}, key };
		if(methods.find(pair) == methods.end())
		{

		}

		methods.insert({pair, std::function<Ret (T&, Args...)>(
			[method](T& clazz, Args... params)
			{
				return (clazz.*method)(std::forward<Args>(params)...);	
			}
		)});
	}

	template <typename Ret, ReflectableClass T, typename... Args>
	void 
	Reflectable::reflect(std::string key, std::function<Ret (T&, Args...)> func)
	{
		std::pair<std::type_index, std::string> pair { std::type_index {typeid(T)}, key };
		if(methods.find(pair) == methods.end())
		{

		}

		methods.insert({ pair, func });
	}

	template <typename Ret, ReflectableClass T, typename... Args>
	void 
	Reflectable::reflect(std::string key, Ret (*method)(Args...))
	{
		std::pair<std::type_index, std::string> pair { std::type_index {typeid(T)}, key };
		if(methods.find(pair) == methods.end())
		{

		}

		methods.insert({pair, std::function<Ret (std::nullptr_t, Args...)>(
			[method](std::nullptr_t null, Args... params)
			{
				return (*method)(std::forward<Args>(params)...);	
			}
		)});
	}

	template<ReflectableClass T>
	bool 
	Reflectable::exists(std::string key)
	{
		std::pair<std::type_index, std::string> pair { std::type_index {typeid(T)}, key };
		if(methods.find(pair) == methods.end())
		{
			return false;
		}

		return true;
	}

	template <typename Ret, ReflectableClass T, typename... Args>
	Ret
	Reflectable::invoke(T& clazz, std::string key, Args&&... args)
	{
		std::pair<std::type_index, std::string> pair { std::type_index(typeid(T)), key };
		auto method { std::any_cast<std::function<Ret (T&, Args...)>>(methods.at(pair)) };

		return method(clazz, std::forward<Args>(args)...);
	}

	template <typename Ret, ReflectableClass T, typename... Args>
	Ret
	Reflectable::invoke(T* clazz, std::string key, Args&&... args)
	{
		std::pair<std::type_index, std::string> pair { std::type_index(typeid(T)), key };
		auto& method { std::any_cast<std::function<Ret (T, Args...)> &>(methods.at(pair)) };

		return method(*clazz, std::forward<Args>(args)...);
	}

	template <typename Ret, ReflectableClass T, typename... Args>
	Ret 
	Reflectable::invoke(std::nullptr_t null, std::string key, Args&&... args)
	{
		std::pair<std::type_index, std::string> pair { std::type_index(typeid(T)), key };
		auto& method { std::any_cast<std::function<Ret (std::nullptr_t, Args...)> &>(methods.at(pair)) };

		return method(null, std::forward<Args>(args)...);
	}

	template <typename Ret, ReflectableClass T>
	void 
	Reflectable::reflect(std::string key, Ret T::*field)
	{
		std::pair<std::type_index, std::string> pair_getter { 
			std::type_index {typeid(T)}, 
			key 
		};
		if(fields.find(pair_getter) == fields.end())
		{

		}

		fields.insert({pair_getter, std::function<Ret (T&)>(
			[field](T& clazz)
			{
				return (clazz.*field);
			}
		)});

		std::pair<std::type_index, std::string> pair_setter { 
			std::type_index {typeid(T)}, 
			std::format("set_{}", key) 
		};
		if(methods.find(pair_setter) == methods.end())
		{

		}

		methods.insert({pair_setter, std::function<void (T&, Ret)>(
			[field](T& clazz, Ret value)
			{
				(clazz.*field) = value;
			}
		)});
	}

	template <typename Ret, ReflectableClass T>
	Ret 
	Reflectable::field(T& clazz, std::string key)
	{
		std::pair<std::type_index, std::string> pair { std::type_index(typeid(T)), key };
		auto field_getter { std::any_cast<std::function<Ret (T&)>>(fields.at(pair)) };

		return field_getter(clazz);
	}

	template <typename Ret, ReflectableClass T>
	void 
	Reflectable::field(T& clazz, std::string key, Ret new_value)
	{
		std::pair<std::type_index, std::string> pair { 
			std::type_index(typeid(T)), 
			std::format("set_{}", key)  
		};
		auto field_setter { std::any_cast<std::function<void (T&, Ret)>>(methods.at(pair)) };

		field_setter(clazz, new_value);
	}
}
}
