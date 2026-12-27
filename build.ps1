# SPDX-License-Identifier: MPL-2.0
param([string]$Sdk="$PSScriptRoot\..\Adanos-Core\sdk")
$ErrorActionPreference='Stop'
& "$Sdk\build.ps1" -Root $PSScriptRoot -Name ExperienceBar
Push-Location "$PSScriptRoot\build"
try {
    & cl /nologo /std:c++20 /O2 /EHsc /utf-8 /W4 /WX /MD /DUNICODE /D_UNICODE /DNOMINMAX "/I$Sdk" ..\Tests.cpp /Fe:Tests.exe gdiplus.lib user32.lib
    if ($LASTEXITCODE) {throw 'ExperienceBar tests build failed'}
    & .\Tests.exe
    if ($LASTEXITCODE) {throw 'ExperienceBar tests failed'}
} finally {Pop-Location}
