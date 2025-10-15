#ifndef __REFLECTABLE__
#define __REFLECTABLE__

#include <map>
#include <any>
#include <string>
#include <typeindex>
#include <functional>

#define meta_class(CLASS) class CLASS : public Reflectable
#define extends(...) , __VA_ARGS__

namespace spider
{
namespace reflect
{
	class Reflectable;

	template <typename T>
	concept ReflectableClass = std::derived_from<T, reflect::Reflectable>;

	class Reflectable
	{
	protected:
		std::map<std::pair<std::type_index, std::string>, std::any> methods;
		std::map<std::pair<std::type_index, std::string>, std::any> fields;

	public:
		Reflectable() = default;
		virtual ~Reflectable() = default;

		static Reflectable& meta()
		{
			static Reflectable instance;
			return instance;
		}

		template <typename Ret, ReflectableClass T, typename... Args>
		void reflect(std::string key, Ret (T::*method)(Args...));

		template <typename Ret, ReflectableClass T, typename... Args>
		void reflect(std::string key, std::function<Ret (T&, Args...)> func);

		template <typename Ret, ReflectableClass T, typename... Args>
		void reflect(std::string key, Ret (*method)(Args...));

		template<ReflectableClass T>
		bool exists(std::string key);

		/**
		 *------------------------------------------------------------*
		 *	Used for declared class 								  *
		 *------------------------------------------------------------*
		 * 	@arg clazz  -> T&										  *
		 * 	@arg key    -> std::string								  *
		 * 	@arg params -> Args...									  *
		 *------------------------------------------------------------*/
		template <typename Ret, ReflectableClass T, typename... Args>
		Ret invoke(T& clazz, std::string key, Args&&... params);
		/*------------------------------------------------------------*/

		/**
		 *------------------------------------------------------------*
		 *	Used for declared class 								  *
		 *------------------------------------------------------------*
		 * 	@arg clazz  -> T*										  *
		 * 	@arg key    -> std::string								  *
		 * 	@arg params -> Args...									  *
		 *------------------------------------------------------------*/
		template <typename Ret, ReflectableClass T, typename... Args>
		Ret invoke(T* clazz, std::string key, Args&&...);
		/*------------------------------------------------------------*/

		/**
		 *------------------------------------------------------------*
		 *	Used for static method 								  	  *
		 *------------------------------------------------------------*
		 * 	@arg null   -> std::nullptr_t							  *
		 * 	@arg key    -> std::string								  *
		 * 	@arg params -> Args...									  *
		 *------------------------------------------------------------*/
		template <typename Ret, ReflectableClass T, typename... Args>
		Ret invoke(std::nullptr_t null, std::string key, Args&&...);
		/*------------------------------------------------------------*/

		template <typename Ret, ReflectableClass T>
		void reflect(std::string key, Ret T::*field);

		template <typename Ret, ReflectableClass T>
		Ret field(T& clazz, std::string key);

		template <typename Ret, ReflectableClass T>
		void field(T& clazz, std::string key, Ret new_value);
	};

	inline auto& Meta = Reflectable::meta();
}
}

#include "Reflectable.tpp"

#endif