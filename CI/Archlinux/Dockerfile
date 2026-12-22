FROM archlinux:latest
RUN  pacman -Syu --noconfirm \
                      bc make  cmake binutils git wget  file sed gawk grep which  \
                      pkgconf  root cern-vdt protobuf liburing  \
                      gcc gcc-fortran clang  \
                      libzip  hdf5  ccache  && pacman -Scc --noconfirm
