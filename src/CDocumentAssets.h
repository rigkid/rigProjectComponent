#pragma once

/**
 * @file
 * @brief Doc-owned ordered asset list - one entity per imported file row.
 * @details Data only. Each row is an entity with `CAssetRef` (+ optional
 * `CName` / `MEcs::entityName`). `items` is runtime entity order; the file
 * stores path / kind / name, not entity ids. Replaces the plotter-only
 * `CResourceLibrary` so every RigKit app can track document file refs.
 */

#include <entt/entt.hpp>
#include <vector>

namespace rigkit {
namespace ecs {

/**
 * @brief Ordered file-ref entities for one document.
 * @details Lives on the document entity. Each `items` entry should carry
 * `CAssetRef` (and usually a display name via `CName` / entity name).
 */
struct CDocumentAssets {
	std::vector<entt::entity> items;

	bool empty() const { return items.empty(); }

	static constexpr bool kNoProperties = true;
};

} // namespace ecs
} // namespace rigkit
