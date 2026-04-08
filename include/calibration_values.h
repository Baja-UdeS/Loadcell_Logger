// HX711 Loadcell Calibration Values
// SCALE_OFFSET: Zero offset value (tare value) obtained from calibration
// SCALING_FACTOR: Scale factor to convert raw readings to Newtons
// 
// To calibrate:
// 1. Run the HX711 calibration example to find the offset (tare)
// 2. Apply a known force/weight and adjust SCALING_FACTOR to get correct Newton reading
// 3. For weight-based calibration: Force(N) = mass(kg) * 9.81

#define SCALE_OFFSET 7590
#define SCALING_FACTOR 2.169006