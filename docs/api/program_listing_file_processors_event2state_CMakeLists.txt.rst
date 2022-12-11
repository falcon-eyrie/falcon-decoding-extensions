
.. _program_listing_file_processors_event2state_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_event2state_CMakeLists.txt>` (``processors/event2state/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   
   ADD_LIBRARY(event2state "event2state.cpp")
   TARGET_LINK_LIBRARIES(event2state)
   
   if (${TESTING})
       add_executable(event2state_test event2state_test.cpp)
   endif()
