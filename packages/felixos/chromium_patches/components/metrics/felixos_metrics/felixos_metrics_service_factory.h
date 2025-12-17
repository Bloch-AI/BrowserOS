diff --git a/components/metrics/felixos_metrics/felixos_metrics_service_factory.h b/components/metrics/felixos_metrics/felixos_metrics_service_factory.h
new file mode 100644
index 0000000000000..014eb17aba442
--- /dev/null
+++ b/components/metrics/felixos_metrics/felixos_metrics_service_factory.h
@@ -0,0 +1,48 @@
+// Copyright 2025 The Chromium Authors
+// Use of this source code is governed by a BSD-style license that can be
+// found in the LICENSE file.
+
+#ifndef COMPONENTS_METRICS_FELIXOS_METRICS_FELIXOS_METRICS_SERVICE_FACTORY_H_
+#define COMPONENTS_METRICS_FELIXOS_METRICS_FELIXOS_METRICS_SERVICE_FACTORY_H_
+
+#include "base/no_destructor.h"
+#include "components/keyed_service/content/browser_context_keyed_service_factory.h"
+
+namespace content {
+class BrowserContext;
+}  // namespace content
+
+namespace felixos_metrics {
+
+class FelixOSMetricsService;
+
+// Factory for creating FelixOSMetricsService instances per profile.
+class FelixOSMetricsServiceFactory
+    : public BrowserContextKeyedServiceFactory {
+ public:
+  FelixOSMetricsServiceFactory(const FelixOSMetricsServiceFactory&) =
+      delete;
+  FelixOSMetricsServiceFactory& operator=(
+      const FelixOSMetricsServiceFactory&) = delete;
+
+  // Returns the FelixOSMetricsService for |context|, creating one if needed.
+  static FelixOSMetricsService* GetForBrowserContext(
+      content::BrowserContext* context);
+
+  // Returns the singleton factory instance.
+  static FelixOSMetricsServiceFactory* GetInstance();
+
+ private:
+  friend base::NoDestructor<FelixOSMetricsServiceFactory>;
+
+  FelixOSMetricsServiceFactory();
+  ~FelixOSMetricsServiceFactory() override;
+
+  // BrowserContextKeyedServiceFactory:
+  std::unique_ptr<KeyedService> BuildServiceInstanceForBrowserContext(
+      content::BrowserContext* context) const override;
+};
+
+}  // namespace felixos_metrics
+
+#endif  // COMPONENTS_METRICS_FELIXOS_METRICS_FELIXOS_METRICS_SERVICE_FACTORY_H_
\ No newline at end of file
