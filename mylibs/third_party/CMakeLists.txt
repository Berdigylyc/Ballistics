include(FetchContent)

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.17.0
)
FetchContent_MakeAvailable(googletest)

FetchContent_Declare(
        calceph
        GIT_REPOSITORY "https://gitlab.com/mipt_ballistics/third-party/calceph.git"
        GIT_TAG main
)
FetchContent_MakeAvailable(calceph)


FetchContent_Declare(
        sofa
        GIT_REPOSITORY "https://gitlab.com/mipt_ballistics/third-party/sofa.git"
        GIT_TAG main
)
FetchContent_MakeAvailable(sofa)

FetchContent_Declare(
        eigen
        GIT_REPOSITORY "https://gitlab.com/libeigen/eigen.git"
        GIT_TAG master
)
FetchContent_MakeAvailable(eigen)

FetchContent_Declare(
        geographiclib
        GIT_REPOSITORY "https://github.com/geographiclib/geographiclib.git"
        GIT_TAG main
)
FetchContent_MakeAvailable(geographiclib)
