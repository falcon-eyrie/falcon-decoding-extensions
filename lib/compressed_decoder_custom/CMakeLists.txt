include(FetchContent)

FetchContent_Declare(
            decodelib
            GIT_REPOSITORY https://bitbucket.org/kloostermannerflab/py-compressed-kde
            GIT_TAG test-decoding
            GIT_SHALLOW	ON
        )
#SET(FETCHCONTENT_SOURCE_DIR_DECODELIB "/home/chaputmarine/Documents/py-compressed-kde")
#SET(DECODER_SOURCE_DIR "/home/chaputmarine/Documents/py-compressed-kde")

message(STATUS "Populating compressed_decoder  ...")
FetchContent_MakeAvailable(decodelib)
message(STATUS "Done.")

find_package(HDF5 REQUIRED)
add_library(compressed_decoder_custom compressed_decoder_custom.cpp)
target_include_directories(compressed_decoder_custom PUBLIC ${HDF5_INCLUDE_DIRS}
                                                     PUBLIC ${DECODER_SOURCE_DIR}/src
                                                     PUBLIC ${DECODER_BINARY_DIR}
                                                     PUBLIC ${HighFive_SOURCE_DIR}/include)


TARGET_LINK_LIBRARIES(compressed_decoder_custom compressed_decoder)
