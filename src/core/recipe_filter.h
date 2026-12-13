#pragma once
/** @file recipe_filter.h
 * @brief The Strategy interface and concrete recipe search strategies.
 */

#include "recipe.h"
#include <string>

namespace mealplanner {

	/** @brief Abstract Strategy used by RecipeManager::findRecipes.
	 * @details A caller can replace the filtering algorithm without changing the catalog.
	 */
	class RecipeFilter {
	public:
		/** @brief Allows safe destruction through a base pointer. */
		virtual ~RecipeFilter() = default;
		/** @brief Returns whether the recipe meets this strategy's condition. */
		virtual bool matches(const Recipe& recipe) const = 0;
		/** @brief Returns a human-readable description of the search. */
		virtual std::string getDescription() const = 0;
	};

	/** @brief Concrete Strategy that selects one recipe category. */
	class CategoryRecipeFilter : public RecipeFilter {
	private:
		RecipeCategory category;
	public:
		/** @brief Selects a valid category; throws std::invalid_argument otherwise. */
		explicit CategoryRecipeFilter(RecipeCategory new_category);
		/** @copydoc RecipeFilter::matches */
		bool matches(const Recipe& recipe) const override;
		/** @copydoc RecipeFilter::getDescription */
		std::string getDescription() const override;
	};

	/** @brief Concrete Strategy for case-sensitive name substring search. */
	class NameRecipeFilter : public RecipeFilter {
	private:
		std::string query;
	public:
		/** @brief Sets a non-blank query; throws std::invalid_argument otherwise. */
		explicit NameRecipeFilter(const std::string& new_query);
		/** @copydoc RecipeFilter::matches */
		bool matches(const Recipe& recipe) const override;
		/** @copydoc RecipeFilter::getDescription */
		std::string getDescription() const override;
	};

	/** @brief Concrete Strategy for case-sensitive ingredient substring search. */
	class IngredientRecipeFilter : public RecipeFilter {
	private:
		std::string query;
	public:
		/** @brief Sets a non-blank query; throws std::invalid_argument otherwise. */
		explicit IngredientRecipeFilter(const std::string& new_query);
		/** @copydoc RecipeFilter::matches */
		bool matches(const Recipe& recipe) const override;
		/** @copydoc RecipeFilter::getDescription */
		std::string getDescription() const override;
	};

}
