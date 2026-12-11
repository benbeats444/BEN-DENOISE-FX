#define PF_DEEP_COLOR_AWARE 1
#include "AEConfig.h"
#include "AE_Effect.h"
#include "AE_EffectCB.h"
#include "AE_Macros.h"
#include "Param_Utils.h"
#include <cstring>
#include "denoise.hpp"
static PF_Err setup(PF_InData *in_data, PF_OutData *out_data) {
 PF_Err err=PF_Err_NONE; PF_ParamDef def;
 AEFX_CLR_STRUCT(def); PF_ADD_SLIDER("Luma Reduction",0,100,0,100,75,1);
 AEFX_CLR_STRUCT(def); PF_ADD_SLIDER("Chroma Reduction",0,100,0,100,85,2);
 AEFX_CLR_STRUCT(def); PF_ADD_SLIDER("Shadow Bias",0,100,0,100,80,3);
 AEFX_CLR_STRUCT(def); PF_ADD_SLIDER("Shadow Threshold",1,100,1,100,25,4);
 AEFX_CLR_STRUCT(def); PF_ADD_SLIDER("Detail Protection",0,100,0,100,60,5);
 AEFX_CLR_STRUCT(def); PF_ADD_SLIDER("Radius",1,3,1,3,2,6);
 out_data->num_params=7; return err;
}
extern "C" __attribute__((visibility("default"))) PF_Err EffectMain(PF_Cmd cmd,PF_InData* in_data,PF_OutData* out_data,PF_ParamDef* params[],PF_LayerDef* output,void*) {
 switch(cmd){
 case PF_Cmd_ABOUT: std::strcpy(out_data->return_msg,"BEN DENOISE 0.1 - spatial prototype"); break;
 case PF_Cmd_GLOBAL_SETUP: out_data->my_version=PF_VERSION(1,0,0,PF_Stage_DEVELOP,1);out_data->out_flags=PF_OutFlag_DEEP_COLOR_AWARE;out_data->out_flags2=0;break;
 case PF_Cmd_PARAMS_SETUP: return setup(in_data,out_data);
 case PF_Cmd_RENDER: {
  auto& src=params[0]->u.ld;
  if(!src.data||!output->data||src.width!=output->width||src.height!=output->height||src.data==output->data||PF_WORLD_IS_DEEP(&src)!=PF_WORLD_IS_DEEP(output)) return PF_Err_BAD_CALLBACK_PARAM;
  ben::Settings s; s.amount=params[1]->u.sd.value/100.f;s.chroma=params[2]->u.sd.value/100.f;s.shadow=params[3]->u.sd.value/100.f;s.threshold=params[4]->u.sd.value/100.f;s.detail=params[5]->u.sd.value/100.f;s.radius=params[6]->u.sd.value;
  if(PF_WORLD_IS_DEEP(output)) ben::filter(reinterpret_cast<const PF_Pixel16*>(src.data),src.rowbytes,reinterpret_cast<PF_Pixel16*>(output->data),output->rowbytes,src.width,src.height,PF_MAX_CHAN16,s);
  else ben::filter(reinterpret_cast<const PF_Pixel8*>(src.data),src.rowbytes,reinterpret_cast<PF_Pixel8*>(output->data),output->rowbytes,src.width,src.height,PF_MAX_CHAN8,s);
  break;
 }
 default: break;
 }return PF_Err_NONE;
}
