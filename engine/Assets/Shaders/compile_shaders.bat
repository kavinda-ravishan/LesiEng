@REM Parameter    |  Description
@REM -------------|------------------------------------------------------------------------------------------------------------------------------------
@REM /Od          |  Disables optimizations (useful for debugging).
@REM /Zi          |  Enables debug information.
@REM /T <string>  |  Shader type and target version.
@REM /E <string>  |  Shader entry point.
@REM /Fo <string> |  Compiled shader object bytecode.
@REM /Fc <string> |  Outputs an assembly file listing (useful for debugging, checking instruction counts, seeing what kind of code is being generated).

@REM Debug
fxc .\basic.hlsl /Od /Zi /T vs_5_0 /E "VS" /Fo ".\basic_vs.cso" /Fc ".\basic_vs.asm"
fxc .\basic.hlsl /Od /Zi /T ps_5_0 /E "PS" /Fo ".\basic_ps.cso" /Fc ".\basic_ps.asm"

@REM Release
@REM fxc .\basic.hlsl /T vs_5_0 /E "VS" /Fo ".\basic_vs.cso" /Fc ".\basic_vs.asm"
@REM fxc .\basic.hlsl /T ps_5_0 /E "PS" /Fo ".\basic_ps.cso" /Fc ".\basic_ps.asm"
