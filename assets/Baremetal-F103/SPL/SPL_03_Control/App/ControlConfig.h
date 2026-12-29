#ifndef CONTROLCONFIG_H
#define CONTROLCONFIG_H

/* 默认使用软件电机模型。实物编码器的计数倍率和方向需按设备确认。 */
#ifndef USE_ENCODER
#define USE_ENCODER              0
#endif
#define ENCODER_COUNTS_PER_REV   1200U
#define MODEL_FULL_RPM           1000.0f
#define MODEL_TIME_MS             200.0f

#define CONTROL_PERIOD_MS          10U
#define CONTROL_MAX_GAP_MS         30U
#define LOW_SPEED_RPM             300U
#define HIGH_SPEED_RPM            600U
#define LOW_STAGE_MS             2000U
#define HIGH_STAGE_MS            2000U

/* 输出单位为千分比，积分和微分的时间单位为秒。仅针对教学模型整定。 */
#define SPEED_KP                    1.2f
#define SPEED_KI                    5.0f
#define SPEED_KD                    0.01f
#define DUTY_MAX                 1000U

#endif
