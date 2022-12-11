
.. _program_listing_file_processors_openephysZMQ_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_openephysZMQ_CMakeLists.txt>` (``processors/openephysZMQ/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   add_library(openephysZMQ "openephysZMQ.cpp")
   
   add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/channel_generated.h
       DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/channel.fbs
       COMMAND flatc --cpp ${CMAKE_CURRENT_SOURCE_DIR}/channel.fbs
   )
   
   add_custom_target(channelbuffer DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/channel_generated.h)
   
   include_directories(${CMAKE_CURRENT_BINARY_DIR})
   target_link_libraries(openephysZMQ  flatbuffers)
   add_dependencies(openephysZMQ channelbuffer)
