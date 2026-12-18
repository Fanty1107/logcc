## Logcc

### Usage:
- You declare a obj Log_handler and with the log_handler you can log.println(message, status) or only message.

- Each log_handler have a global_status it is used when you dont specify a status on println, and a verbose boolean variable you can set ou unset this option.

- You can build the lib with cmake and test with make and make run, it will run the test file in build
  
- See the example.cpp it covers all cases


### Output:
```bash
[INFO]: usefull info
[WARN]: Func = int main() => warningggggggggg
[ERROR]: Func = int main() |16:16| => CRITICAL ERROR	(File example.cpp)

	Line : 16 => log.println("CRITICAL ERROR", STATUS::ERROR);

[DEBUG]: Func = int main() |17:16| => check this out	(File example.cpp)
[UNKNOWN]: check this line: 18 in example.cpp => log.println("unkown", STATUS::UNKNOWN);
[DEBUG]: Func = int main() |19:16| => DEBUG STATS	(File example.cpp)
[ERROR]: Func = int main() |21:16| => ERROR STATS	(File example.cpp)

	Line : 21 => log.println("ERROR STATS");

[DEBUG]: Func = void foo() |8:16| => from foo	(File example.cpp)
```
