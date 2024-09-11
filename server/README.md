# Guidance v3 Server

C++ backend server.

Sample VS Code launch.json for debugging on MAC (Requires lldb-mi installed):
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
                {"name": "MOCK_RUN", "value": "./mock_data/std_bin_mock.bin"}
            ],
            "externalConsole": false,
            "MIMode": "lldb",
            "miDebuggerPath": "/usr/local/bin/lldb-mi",
            "setupCommands": [
                {
                    "description": "Enable pretty-printing for gdb",
                    "text": "-enable-pretty-printing",
                    "ignoreFailures": true
                }
            ],
            "preLaunchTask": "CMake: build",
            "logging": {
                "engineLogging": true,
                "trace": true,
                "traceResponse": true
            }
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
