@echo off

set INPUT_1=c:\repos\ImmerseDemo_UE554\Plugins\Wwise\ThirdParty\include\AK\Plugin\ImmerseAsyncTypes.h
set INPUT_2=c:\repos\ImmerseDemo_UE554\Plugins\Wwise\ThirdParty\include\AK\Plugin\ImmerseUITypes.h

set INPUT=%INPUT_1% %INPUT_2%
rem set INPUT=%INPUT_2%

x64\Debug\reflect.exe ^
  %INPUT% ^
  -t SEhmUiParameters ^
  obj ^
  c:\repos\ImmerseDemo_UE554\Source\ImmerseApiHelper ^
  ImmerseTypesReflection_generated
