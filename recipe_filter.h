#pragma once

#include "recipe.h"
#include <string>

namespace mealplanner {

	class RecipeFilter {
	public:
		virtual ~RecipeFilter() = default;
		virtual bool matches(const Recipe& recipe) const = 0;
		virtual std::string getDescription() const = 0;
	};

	class NameRecipeFilter : public RecipeFilter {
	private:
		std::string query;
	public:
		explicit NameRecipeFilter(const std::string& new_query);
		bool matches(const Recipe& recipe) const override;
		std::string getDescription() const override;
	};

	class IngredientRecipeFilter : public RecipeFilter {
	private:
		std::string query;
	public:
		explicit IngredientRecipeFilter(const std::string& new_query);
		bool matches(const Recipe& recipe) const override;
		std::string getDescription() const override;
	};

}
