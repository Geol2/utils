# 빌드 환경 설정 (Windows / vcpkg)

## 요구 사항

- Visual Studio 2026 (v18) Community 이상 — "C++를 사용한 데스크톱 개발" 워크로드
- CMake 4.x (VS 내장 CMake 사용 가능)
- vcpkg
- 환경변수 `VCPKG_ROOT`

## vcpkg 설정

`CMakePresets.json`은 툴체인 파일을 아래 경로에서 찾습니다.

```
$env{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake
```

그래서 **`VCPKG_ROOT` 환경변수가 꼭 설정돼 있어야 합니다.**

### 방법 1. VS에 들어 있는 vcpkg 사용

```bat
setx VCPKG_ROOT "C:\Program Files\Microsoft Visual Studio\18\Community\VC\vcpkg"
```

> VS 내장 vcpkg는 manifest 모드에서만 동작합니다. 프로젝트 루트에 `vcpkg.json`이 있어야 합니다.

### 방법 2. vcpkg 별도 설치

```bat
cd C:\
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
bootstrap-vcpkg.bat
setx VCPKG_ROOT "C:\vcpkg"
```

### 방법 3. 로컬 전용 preset 사용 (환경변수 없이)

프로젝트 루트에 `CMakeUserPresets.json`을 만듭니다. 이 파일은 git에 올리지 않습니다.

```json
{
  "version": 3,
  "configurePresets": [
    {
      "name": "local",
      "inherits": "default",
      "environment": {
        "VCPKG_ROOT": "C:/vcpkg"
      }
    }
  ]
}
```

`inherits`에는 `CMakePresets.json`에 정의된 preset 이름을 넣습니다.

### 설정 확인

```bat
echo %VCPKG_ROOT%
dir "%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake"
```

## 설정 후 꼭 할 일

1. **VS Code나 Visual Studio를 완전히 종료한 뒤 다시 실행합니다.** `setx`로 설정한 값은 이미 열려 있는 프로세스와 터미널에는 반영되지 않습니다.
2. **CMake 캐시를 지웁니다.** `build/` 폴더를 삭제하거나, VS Code에서 `Ctrl+Shift+P` → `CMake: Delete Cache and Reconfigure`를 실행합니다.

## 트러블슈팅

### `Could not find toolchain file: "/scripts/buildsystems/vcpkg.cmake"`

```
CMake Error at .../CMakeDetermineSystem.cmake:159 (message):
  Could not find toolchain file:
   "/scripts/buildsystems/vcpkg.cmake"
Call Stack (most recent call first):
  CMakeLists.txt:3 (project)
```

- **원인:** `VCPKG_ROOT`가 비어 있습니다. 그래서 툴체인 경로 앞부분이 사라지고 `/scripts/...`만 남습니다. VS의 Developer Command Prompt에서는 자동으로 설정되지만, VS Code를 일반적으로 실행하면 설정되지 않습니다.
- **해결:** 위 "vcpkg 설정"에서 방법 하나를 적용합니다. 그다음 에디터를 재시작하고 CMake 캐시를 삭제한 뒤 다시 configure합니다.

### 경로에 공백이 있어 실패하는 경우

`C:\Program Files\...` 경로 때문에 문제가 생기면 vcpkg를 `C:\vcpkg`처럼 공백 없는 경로에 따로 설치합니다(방법 2).