# Guidance v3 Server

C++ backend server.

## Development

Easy setup: Use VS Code Dev Containers Extension and use the template in .devcontainer/devcontainer.json.
To use the frontend, just build it (read the README in ../ui4/).

The code is written for Linux. It also works on MacOS, although some features are not implementend there. Windows is not supported.

Sample VS Code launch.json for debugging on linux:
```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "C++ Debug",
            "type": "cppdbg",
            "request": "launch",
            "program": "${workspaceFolder}/build/NavigationServerExec",
            "args": [],
            "stopAtEntry": false,
            "cwd": "${workspaceFolder}",
            "environment": [
                {
                    "name": "MOCK_RUN",
                    "value": "./mock_data/std_bin_mock.bin"
                },
                {
                    "name": "DOC_ROOT",
                    "value": "ui4/dist/"
                },
                {
                    "name": "DB_PATH",
                    "value": "navigation.sqlite3"
                }
            ],
            "externalConsole": false,
            "preLaunchTask": "CMake: build",
            "miDebuggerPath": "/usr/bin/gdb"
        }
    ]
}
```

Please format your code before commiting. It will anyways crash in the pipeline. Therefore install clang-format and set it on path.
VS Code: Install the clang-format extension and add this to your settings.json:
```json
{
    "editor.formatOnSave": true
}
```

Do not forget to set correct c++ properties:
```json
{
    "configurations": [
        {
            "name": "Linux",
            "includePath": [
                "${workspaceFolder}/**"
            ],
            "defines": [],
            "compilerPath": "/usr/bin/gcc",
            "cStandard": "c17",
            "cppStandard": "c++20",
            "intelliSenseMode": "linux-gcc-x64",
            "configurationProvider": "ms-vscode.cmake-tools"
        }
    ],
    "version": 4
}
```