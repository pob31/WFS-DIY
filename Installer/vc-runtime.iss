; The Visual C++ runtime, for both installers (the app's and the DAW plugins').
; Included at the END of a script: it has a [Files] and a [Code] section, and the
; script that includes it must not define PrepareToInstall or NeedRestart.
;
; Everything we build uses the runtime as DLLs. Without it the app does not start
; and a DAW does not load the plugins; with one from before Visual Studio 2022
; 17.10 a program built with a newer compiler can crash at its first std::mutex.
; So it is installed when it is missing or older than the one we bring.
;
; tools\windows\stage-vc-redist.ps1 puts it in Installer\redist\.

#define VcRedist AddBackslash(ExtractFileDir(__PATHFILENAME__)) + "redist\vc_redist.x64.exe"
#if !FileExists(VcRedist)
  #error Installer\redist\vc_redist.x64.exe is missing: run tools\windows\stage-vc-redist.ps1 first
#endif
#define VcMajor
#define VcMinor
#define VcBuild
#define VcRevision
#expr GetVersionComponents(VcRedist, VcMajor, VcMinor, VcBuild, VcRevision)

[Files]
Source: "{#VcRedist}"; Flags: dontcopy noencryption

[CustomMessages]
VcRuntimeStatus=Installing the Microsoft Visual C++ runtime...
french.VcRuntimeStatus=Installation de l'environnement d'exécution Microsoft Visual C++...
VcRuntimeFailed=The Microsoft Visual C++ runtime could not be installed (code %1). Without it %2 may not start. It can be downloaded from Microsoft: https://aka.ms/vs/18/release/vc_redist.x64.exe
french.VcRuntimeFailed=L'environnement d'exécution Microsoft Visual C++ n'a pas pu être installé (code %1). Sans lui, %2 risque de ne pas démarrer. Il peut être téléchargé chez Microsoft : https://aka.ms/vs/18/release/vc_redist.x64.exe

[Code]
var
  VcNeedsRestart: Boolean;

function VcRuntimeIsHere(): Boolean;
var
  Installed, Major, Minor, Build: Cardinal;
  Key: String;
begin
  Key := 'SOFTWARE\Microsoft\VisualStudio\14.0\VC\Runtimes\x64';
  Result := RegQueryDWordValue(HKLM64, Key, 'Installed', Installed) and (Installed = 1)
        and RegQueryDWordValue(HKLM64, Key, 'Major', Major)
        and RegQueryDWordValue(HKLM64, Key, 'Minor', Minor)
        and RegQueryDWordValue(HKLM64, Key, 'Bld', Build)
        and ((Major > {#VcMajor})
             or ((Major = {#VcMajor}) and ((Minor > {#VcMinor})
                                           or ((Minor = {#VcMinor}) and (Build >= {#VcBuild})))));
  if Result then
    Log(Format('Visual C++ runtime %d.%d.%d is installed, {#VcMajor}.{#VcMinor}.{#VcBuild} is not needed', [Major, Minor, Build]))
  else
    Log('Visual C++ runtime missing or older than {#VcMajor}.{#VcMinor}.{#VcBuild}');
end;

function PrepareToInstall(var NeedsRestart: Boolean): String;
var
  ResultCode: Integer;
begin
  Result := '';
  if VcRuntimeIsHere() then
    Exit;

  WizardForm.PreparingLabel.Caption := CustomMessage('VcRuntimeStatus');
  WizardForm.PreparingLabel.Visible := True;
  ExtractTemporaryFile('vc_redist.x64.exe');
  if not Exec(ExpandConstant('{tmp}\vc_redist.x64.exe'), '/install /quiet /norestart', '', SW_SHOWNORMAL, ewWaitUntilTerminated, ResultCode) then
    ResultCode := -1;
  Log(Format('vc_redist.x64.exe: %d', [ResultCode]));

  // 3010: done, after a restart. 1638: a newer one is there already
  if ResultCode = 3010 then
    VcNeedsRestart := True
  else if (ResultCode <> 0) and (ResultCode <> 1638) then
    // Said, not refused: the files may well be there without the registry knowing
    SuppressibleMsgBox(FmtMessage(CustomMessage('VcRuntimeFailed'), [IntToStr(ResultCode), '{#MyAppName}']), mbError, MB_OK, IDOK);
end;

// A very silent install restarts the computer without asking when this says so
function NeedRestart(): Boolean;
begin
  Result := VcNeedsRestart and not WizardSilent();
  if VcNeedsRestart and WizardSilent() then
    Log('The Visual C++ runtime asks for a restart of the computer: left to whoever installs');
end;
