close all
clear all

format long
z=load ('plot.xy');

f=z(:,2);

figure (1)
plot(f)

nn=length(f);




ft=my_fft(f,nn,1);


for k = 1:nn
dum=ft(k)
end

return;



for k = 1:nn
ft(k)=1/nn*exp(2*pi*1i*k*255/(nn*1))*ft(k);
end

ftt=my_fft(ft,nn,-1);

figure (2)
plot(real(ftt))

