#pragma once

#include <string>
#include <vector>
#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Document envelope fields. Data only.
 * @details Lives on the entity `project::bindDocument` names for this registry.
 * Save writes these fields into the file's `document` object.
 * `colorSpace` speaks `document.colorSpace` (empty = untagged; hosts that must
 * convert untagged RGB treat it as `srgb`). `defaultUnit` is a host session
 * unit (not written to `document.defaultUnit` on the wire; scene units travel
 * on the root `rig.spatial.frame`).
 * `pdfX` / `outputCondition` / `trapped` / `outputProfile` drive PDF/X emit.
 * `untaggedRgbProfile` / `renderingIntent` are portable colour-conversion policy
 * (Rig document fields); `outputProfile` stays a host ICC path.
 */
struct CProject {
	std::string title = "Untitled";
	std::string path;
	std::string author;
	std::string createdAt;
	std::string modifiedAt;
	// Format the document was read with (info); the writer stamps
	// kFormatMajor / kFormatMinor from ProjectJson.h on save.
	int formatMajor = 1;
	int formatMinor = 1;
	int activePageIndex = 0;
	std::string defaultUnit = "px"; ///< Host session unit (mirrored on root CSpatialFrame)
	std::string colorSpace;			///< Speaks document.colorSpace; empty = untagged
	std::string language; ///< Speaks document.language (BCP 47, e.g. en-GB); empty = host default
	std::string pdfX;	  ///< e.g. PDF/X-4; empty = not PDF/X
	std::string outputCondition; ///< OutputConditionIdentifier (FOGRA39, ...)
	std::string outputRegistry = "http://www.color.org";
	std::string outputProfile;				 ///< Host path to ICC for DestOutputProfile
	std::string trapped = "unknown";		 ///< unknown | true | false
	std::string untaggedRgbProfile = "srgb"; ///< Well-known RGB token for untagged raster
	std::string renderingIntent = "relative-colorimetric"; ///< ICC intent kebab literal
	bool dirty = false;

	std::vector<sProp> GetProperties() {
		return {{0, "Title", EPT_STRING, &title},
				{1, "Path", EPT_STRING, &path},
				{2, "Author", EPT_STRING, &author},
				{3, "Created", EPT_STRING, &createdAt},
				{4, "Modified", EPT_STRING, &modifiedAt},
				{5, "Format Major", EPT_INT, &formatMajor},
				{6, "Format Minor", EPT_INT, &formatMinor},
				{7, "Active Page", EPT_INT, &activePageIndex},
				{8, "Default Unit", EPT_STRING, &defaultUnit},
				{9, "Color Space", EPT_STRING, &colorSpace},
				{10, "Language", EPT_STRING, &language},
				{11, "PDF/X", EPT_STRING, &pdfX},
				{12, "Output Condition", EPT_STRING, &outputCondition},
				{13, "Output Registry", EPT_STRING, &outputRegistry},
				{14, "Output Profile", EPT_STRING, &outputProfile},
				{15, "Trapped", EPT_STRING, &trapped},
				{16, "Untagged RGB Profile", EPT_STRING, &untaggedRgbProfile},
				{17, "Rendering Intent", EPT_STRING, &renderingIntent},
				{18, "Dirty", EPT_BOOL, &dirty}};
	}
};

} // namespace ecs
} // namespace rigkit
