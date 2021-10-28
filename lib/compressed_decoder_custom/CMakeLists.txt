include(FetchContent)

FetchContent_Declare(
            decodelib
			GIT_REPOSITORY https://bitbucket.org/kloostermannerflab/fklab-compressed-decoder
			GIT_SHALLOW	ON
			GIT_TAG falcon_test
		)
message(STATUS "Populating compressed_decoder  ...")
FetchContent_MakeAvailable(decodelib)
message(STATUS "Done.")

find_package(HDF5 REQUIRED)
add_library(compressed_decoder_custom compressed_decoder_custom.cpp)
target_include_directories(compressed_decoder_custom PUBLIC ${HDF5_INCLUDE_DIRS}
                                                     PUBLIC ${DECODER_SOURCE_DIR}/src
                                                     PUBLIC ${DECODER_SOURCE_DIR}/ext/HighFive-1.4/include)


TARGET_LINK_LIBRARIES(compressed_decoder_custom compressed_decoder)
