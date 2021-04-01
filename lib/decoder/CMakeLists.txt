include(FetchContent)

SET(FETCHCONTENT_SOURCE_DIR_compressed_decoder /home/chaputmarine/Documents/fklab-compressed-decoder)
message(STATUS "Adding compressed_decoder in development mode.")

FetchContent_Declare(
            compressed_decoder
			GIT_REPOSITORY /home/chaputmarine/Documents/fklab-compressed-decoder
			GIT_SHALLOW	ON
		)

FetchContent_GetProperties(compressed_decoder )
if(NOT compressed_decoder_POPULATED)
    message(STATUS "Populating compressed_decoder  ...")
    FetchContent_Populate(compressed_decoder )
    add_subdirectory(${compressed_decoder_SOURCE_DIR} ${compressed_decoder_BINARY_DIR})
    message(STATUS "Done.")
endif()
include_directories(BEFORE SYSTEM ${compressed_decoder_BINARY_DIR})
add_library(decoder decoder.cpp)

TARGET_LINK_LIBRARIES( decoder SHARED compressed_decoder)
