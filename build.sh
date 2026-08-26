if [[ "$1" ]]; then
	buildType="$1"
else
	read -p "Build type: " buildType
fi
mkdir -p bin
if [[ "${buildType^}" = "Web" ]]; then
	if [[ "$2" ]]; then
		buildType="$2"
	else
		buildType="Release"
	fi

	if [ "${buildType^}" != "Debug" ] && [ "${buildType^}" != "Release" ]; then
		buildType="Debug"
	fi
	mkdir -p build.web
	emcmake.py cmake -S . -B ./build.web -G "Ninja" -DBUILD_SHARED_LIBS=OFF -DCMAKE_BUILD_TYPE="${buildType^}" -DPLATFORM=Web
	emmake.py cmake --build ./build.web
	cd ..
	exit
elif [ "${buildType^}" != "Debug" ] && [ "${buildType^}" != "Release" ]; then
	buildType="Debug"
fi
mkdir -p build
cmake -S . -B ./build -G "Ninja" -DCMAKE_BUILD_TYPE="${buildType^}"
cmake --build ./build
exit
