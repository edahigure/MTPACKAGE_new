% a version of the finite Fourier Transform adapted from the numerical recipes book
function [DAT]=my_fft(DAT,nn,isign)
                  
      %integer*4 n,mmax,m,j,istep,i,nn,k,ii,jj
      %complex*8 wtemp,w,wp,theta
      %Double precision for the trigonometric recurrences.
      %complex*16 tempr,tempi,DAT(nn),temp,ci
      %real *8 pi
      
      ci=1i;
      pi=4*atan(1.0);

      n=LSHIFT(nn,1);  
      
      j=1;
      i=1;

      
      while(i<n)
%This is the bit-reversal section of the !routine.
		     if (j > i)
 
            jj=floor(j/2.0) + 1;
            ii=floor(i/2.0) + 1;
            temp=DAT(jj);
            DAT(jj)=DAT(ii);
            DAT(ii)=temp; 


		     end 
		     m=nn;        
		     while (m >= 2 && j > m) 
		        j=j-m;
		        m=RSHIFT(m,1);
			   end
         j=j+m;
		   i=i+2;
      end 

%Here begins the Danielson-Lanczos section of the routine.
      mmax=2;
      while (n > mmax) 
      
	%Outer loop executed log2 nn times.
         istep=LSHIFT(mmax,1);   
		     theta=isign*(2*pi/mmax);
	%Initialize the trigonometric recurrence.
		     w=1;
         m=1;
         while(m < mmax)
         i=m;
         while(i <= n)
		     j=i+mmax;
         jj=floor(j/2.0)+1;
         ii=floor(i/2.0)+1;
         
		     temp=w*DAT(jj);
		     DAT(jj) = DAT(ii) - temp;
		     DAT(ii) = DAT(ii) + temp;

		     i=i+istep;
         end
         w=w*exp(theta*ci);
         m=m+2;
		     end
		     mmax=istep;
	%Here are the two nested inner loops.
	%This is the Danielson-Lanczos formula:
	%Trigonometric recurrence.

      end
end 

function [y]=LSHIFT(m,k) 
      y=m*2^k;
end

function [y]=RSHIFT(m,k)       
     y=m/(2^k);            
end 

