Установка SFML в помощью vcpkg:

git clone https://github.com/microsoft/vcpkg.git C:\vcpkg

C:\vcpkg\bootstrap-vcpkg.bat

C:\vcpkg\vcpkg install "sfml[graphics]:x64-windows"

C:\vcpkg\vcpkg integrate install
^ тут желаемый путь

Debug | x64 → Linker → Input → Additional Dependencies:

sfml-graphics-d.lib;sfml-window-d.lib;sfml-system-d.lib;%(AdditionalDependencies)

Release | x64 → Linker → Input → Additional Dependencies:

sfml-graphics.lib;sfml-window.lib;sfml-system.lib;%(AdditionalDependencies)



Управление:

1 / 2 / 3 - режимы discrete / CCD / multi-rate

T - следующая сцена

R - начать заново

S - увеличить начальную скорость снаряда на 500 px/s

Shift + S - уменьшить на 500 px/s

E - увеличить коэффициент восстановления на 0.1

Shift + E - уменьшить на 0.1

F - изменить частоту шагов физики

Space - пауза

N - сделать один шаг(на паузе)

H - скрыть/показать HUD

Esc - закрыть
