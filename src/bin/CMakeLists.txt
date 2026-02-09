
add_executable( lmsp lmsp.cpp )
target_link_libraries( lmsp lmsplib )

add_executable( glsp glsp.cpp )
target_link_libraries( glsp lmsplib )

add_executable( tyy tyy.cpp )
target_link_libraries( tyy lmsplib )
