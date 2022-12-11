
.. _program_listing_file_processors_distributor_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_distributor_CMakeLists.txt>` (``processors/distributor/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   
   ADD_LIBRARY(distributor "distributor.cpp")
   TARGET_LINK_LIBRARIES(distributor utilities neuralynx)
