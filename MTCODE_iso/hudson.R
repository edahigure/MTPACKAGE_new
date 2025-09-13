
library(RFOC)


postscript("plot1.eps", horizontal=FALSE, onefile=FALSE,
             height=6, width=6, pointsize=10)

hudson.net()

dfrm <- read.table("M_data", header=FALSE)
Mtens<-as.matrix(dfrm)

M1 <- matrix(c(Mtens[1], Mtens[4], Mtens[5], Mtens[4],
Mtens[2], Mtens[6], Mtens[5],Mtens[6],
Mtens[3]), ncol=3, nrow=3, byrow=TRUE)


E1 <-  eigen(M1)

hudson.plot(E1$values)

dev.off()



