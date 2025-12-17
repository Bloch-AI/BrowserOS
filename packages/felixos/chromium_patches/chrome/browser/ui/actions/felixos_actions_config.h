diff --git a/chrome/browser/ui/actions/felixos_actions_config.h b/chrome/browser/ui/actions/felixos_actions_config.h
new file mode 100644
index 0000000000000..3900759f40883
--- /dev/null
+++ b/chrome/browser/ui/actions/felixos_actions_config.h
@@ -0,0 +1,69 @@
+// Copyright 2025 The Chromium Authors
+// Use of this source code is governed by a BSD-style license that can be
+// found in the LICENSE file.
+
+#ifndef CHROME_BROWSER_UI_ACTIONS_FELIXOS_ACTIONS_CONFIG_H_
+#define CHROME_BROWSER_UI_ACTIONS_FELIXOS_ACTIONS_CONFIG_H_
+
+#include <string>
+#include <string_view>
+
+#include "base/containers/contains.h"
+#include "base/containers/fixed_flat_set.h"
+#include "chrome/browser/ui/actions/chrome_action_id.h"
+#include "chrome/browser/ui/ui_features.h"
+#include "chrome/browser/ui/views/side_panel/side_panel_entry_key.h"
+#include "chrome/common/chrome_features.h"
+#include "chrome/browser/extensions/felixos_extension_constants.h"
+#include "ui/actions/actions.h"
+
+namespace felixos {
+
+// Native action IDs for FelixOS panels that need special treatment
+// These actions will:
+// - Always be pinned
+// - Show text labels
+// - Have high flex priority (always visible)
+constexpr auto kFelixOSNativeActionIds =
+    base::MakeFixedFlatSet<actions::ActionId>({
+        kActionSidePanelShowThirdPartyLlm,
+        kActionSidePanelShowClashOfGpts,
+    });
+
+// Check if an action ID is a FelixOS action (native or extension)
+inline bool IsFelixOSAction(actions::ActionId id) {
+  // Check native actions
+  if (kFelixOSNativeActionIds.contains(id)) {
+    return true;
+  }
+
+  // Check extension actions using the allowed extensions from felixos constants
+  for (const char* ext_id : extensions::felixos::kAllowedExtensions) {
+    auto ext_action_id = actions::ActionIdMap::StringToActionId(
+        SidePanelEntryKey(SidePanelEntryId::kExtension, std::string(ext_id))
+            .ToString());
+    if (ext_action_id && id == *ext_action_id) {
+      return true;
+    }
+  }
+
+  return false;
+}
+
+
+// Get the feature flag for a native FelixOS action
+inline const base::Feature* GetFeatureForFelixOSAction(actions::ActionId id) {
+  switch (id) {
+    case kActionSidePanelShowThirdPartyLlm:
+      return &features::kThirdPartyLlmPanel;
+    case kActionSidePanelShowClashOfGpts:
+      return &features::kClashOfGpts;
+    default:
+      return nullptr;
+  }
+}
+
+}  // namespace felixos
+
+#endif  // CHROME_BROWSER_UI_ACTIONS_FELIXOS_ACTIONS_CONFIG_H_
+
