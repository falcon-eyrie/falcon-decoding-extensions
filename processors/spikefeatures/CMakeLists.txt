
ADD_LIBRARY(spikefeatures "spikefeatures.cpp" )

find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    TARGET_LINK_LIBRARIES(spikefeatures  PUBLIC OpenMP::OpenMP_CXX)

else()
    TARGET_LINK_LIBRARIES(spikefeatures)
endif()
