#include <assert.h>
#include <stdio.h>
#include "../firmware/main/Bsp/Src/treatment_hw.c"

static uint32_t tick;
static bool read_ok=true, enabled;
static float pressure=100;
static Ads1220Result diagnostic=ADS1220_RESULT_OK;
static PressureTuningProfile profile={20000,20000,100,0.5f};
uint32_t HAL_GetTick(void) {return tick;}
void AppLog_Write(const char *level,const char *fmt,...) {(void)level;(void)fmt;}
bool EyeDriver_ReadTemperature(float *p) {*p=40;return true;}
bool Ads1220Driver_ReadRaw(int32_t *raw) {*raw=123;return read_ok;}
bool Ads1220Driver_Ready(void) {return true;}
bool Ads1220Driver_ZeroValid(void) {return true;}
int32_t Ads1220Driver_ZeroRaw(void) {return 0;}
float Ads1220Driver_PressureFromRaw(int32_t raw,float target) {(void)raw;(void)target;return pressure;}
Ads1220Result Ads1220Driver_CheckSensor(void) {return diagnostic;}
const PressureTuningProfile *PressureTuning_ProfileForTarget(float target) {(void)target;return &profile;}
void Tmc5130Driver_Init(void) {}
void Tmc5130Driver_Enable(bool value) {enabled=value;}
void Tmc5130Driver_Stop(void) {enabled=false;}
bool Tmc5130Driver_SetSpeed(int32_t speed) {(void)speed;return true;}
bool Tmc5130Driver_Configure(void) {return true;}
bool Tmc5130Driver_Probe(void) {return true;}
HAL_StatusTypeDef Tmc5130Driver_Write(uint8_t a,uint32_t v) {(void)a;(void)v;return HAL_OK;}
HAL_StatusTypeDef Tmc5130Driver_Read(uint8_t a,uint32_t *v) {(void)a;*v=0;return HAL_OK;}

static void start(PressureStage stage) {
    tick=10000;read_ok=true;pressure=100;diagnostic=ADS1220_RESULT_OK;
    assert(TreatmentHw_PressureStart(450));
    g_pressure_stage=stage;
}
int main(void) {
    float measured;
    start(PRESS_STAGE_FAST);
    for (int i=0;i<3;i++) {tick+=20;assert(TreatmentHw_PressureStep(450,&measured)==APP_FAULT_NONE);}
    pressure=741;tick+=20;
    assert(TreatmentHw_PressureStep(450,&measured)==APP_FAULT_NONE);
    assert(g_pressure_command==0 && measured<700 && !g_overpressure.timing);
    for(int i=0;i<100 && !g_overpressure.timing;i++) {
        tick+=20;assert(TreatmentHw_PressureStep(450,&measured)==APP_FAULT_NONE);
    }
    assert(g_overpressure.timing && measured>=700);
    tick+=1999;assert(TreatmentHw_PressureStep(450,&measured)==APP_FAULT_NONE);
    tick++;assert(TreatmentHw_PressureStep(450,&measured)==APP_FAULT_OVER_PRESSURE);
    start(PRESS_STAGE_RETRACT);
    tick+=4900;read_ok=false;
    assert(TreatmentHw_PressureStep(450,&measured)==APP_FAULT_NONE);
    assert(!enabled && !TreatmentHw_PressureSampleValid());
    tick+=500;read_ok=true;
    assert(TreatmentHw_PressureStep(450,&measured)==APP_FAULT_NONE);
    assert(enabled && g_pressure_stage==PRESS_STAGE_RETRACT);
    assert(tick-g_pressure_stage_ms==4900);
    /* A real 5 second release timeout still faults; it is not suppressed. */
    tick+=101;
    assert(TreatmentHw_PressureStep(450,&measured)==APP_FAULT_NONE);
    tick+=100;assert(TreatmentHw_PressureStep(450,&measured)==APP_FAULT_NONE);
    tick+=100;assert(TreatmentHw_PressureStep(450,&measured)==APP_FAULT_PRESSURE_SENSOR);
    assert(!enabled);

    start(PRESS_STAGE_HOLD);pressure=450;
    g_pressure_hold_timer_started=true;g_pressure_hold_started_ms=tick-400;
    read_ok=false;assert(TreatmentHw_PressureStep(450,&measured)==APP_FAULT_NONE);
    tick+=1000;read_ok=true;
    assert(TreatmentHw_PressureStep(450,&measured)==APP_FAULT_NONE);
    assert(g_pressure_stage==PRESS_STAGE_HOLD && g_pressure_hold_timer_started);
    assert(tick-g_pressure_hold_started_ms==400);

    start(PRESS_STAGE_FAST);read_ok=false;
    for(int i=0;i<3;i++) {
        assert(TreatmentHw_PressureStep(450,&measured)==(i==2?APP_FAULT_PRESSURE_COMM:APP_FAULT_NONE));
        assert(!enabled);tick+=100;
    }
    start(PRESS_STAGE_RETRACT);
    pressure_begin_recovery("test motor reset during release");
    tick+=APP_TMC_RECOVERY_RETRY_MS;
    assert(TreatmentHw_PressureStep(450,&measured)==APP_FAULT_NONE);
    assert(enabled && g_pressure_stage==PRESS_STAGE_RETRACT);
    puts("PASS: pressure recovery preserves active-time deadlines, hold and release; persistent faults stop");
}
