#ifndef CONFIG_H
#define CONFIG_H
#ifndef FEATURE_SENSOR
#define FEATURE_SENSOR 1
#endif
#ifndef FEATURE_PROTECTION
#define FEATURE_PROTECTION 1
#endif
#ifndef FEATURE_UART
#define FEATURE_UART 1
#endif
#ifndef FEATURE_LOGGING
#define FEATURE_LOGGING 1
#endif
#ifndef FEATURE_TELEMETRY
#define FEATURE_TELEMETRY 1
#endif
#define VALID_FLAG(x) ((x)==0 || (x)==1)
#if !VALID_FLAG(FEATURE_SENSOR) || !VALID_FLAG(FEATURE_PROTECTION) || !VALID_FLAG(FEATURE_UART) || !VALID_FLAG(FEATURE_LOGGING) || !VALID_FLAG(FEATURE_TELEMETRY)
#error "Feature flags must be binary"
#endif
_Static_assert(VALID_FLAG(FEATURE_SENSOR) && VALID_FLAG(FEATURE_PROTECTION) && VALID_FLAG(FEATURE_UART) && VALID_FLAG(FEATURE_LOGGING) && VALID_FLAG(FEATURE_TELEMETRY), "Invalid flags");
#undef VALID_FLAG
#if FEATURE_PROTECTION && !FEATURE_SENSOR
#error "Protection requires sensor"
#endif
#if FEATURE_LOGGING && !FEATURE_UART
#error "Logging requires UART"
#endif
#if FEATURE_TELEMETRY && (!FEATURE_SENSOR || !FEATURE_UART)
#error "Telemetry requires sensor and UART"
#endif
#define TEMP_LIMIT 800
_Static_assert(TEMP_LIMIT > 0, "Invalid temperature limit");
#define DEVICE_LIST(X) X(RELAY, 5U, 1U) X(ALARM, 3U, 0U)
#define FAULT_LIST(X) X(FAULT_NONE, "No fault") X(FAULT_OVERTEMP, "Overtemperature")
#endif
