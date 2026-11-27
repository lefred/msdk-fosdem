# fosdem

Edit the implementation in `src/`. Update the manifest and declarations when
adding functions, then run `msdk generate`. Keep the SDK headers and generated
files in version control for standalone builds.

Build on Linux with CMake and a C++ compiler. Use MariaDB server development
headers for MariaDB, or the upstream source `include/` directory for MySQL.
Use headers matching the deployment. For example:

```sh
cmake -S . -B build -DMSDK_BACKEND=mariadb -DMSDK_SERVER_INCLUDE=/usr/include/mysql/server
cmake --build build
```

The selected backend's `generated/` directory contains install and uninstall
SQL. Stage the module in the server's plugin directory before installing.
