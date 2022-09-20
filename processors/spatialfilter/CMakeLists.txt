#find_package(Armadillo REQUIRED)

ADD_LIBRARY(spatialfilter "spatialfilter.cpp")
#TARGET_LINK_LIBRARIES(spatialfilter ${ARMADILLO_LIBRARIES})
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -larmadillo -DARMA_DONT_USE_WRAPPER -DARMA_USE_BLAS -DARMA_USE_LAPACK -lblas -llapack")
