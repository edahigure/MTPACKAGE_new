      function [d]=dist(lon_1,lat_1,lon_2,lat_2) 
      R=6378.1370;
      D_lat=lat_2-lat_1;
      D_lon=lon_2-lon_1;
      a=sin(D_lat/2.0)^2 +cos(lat_1)*cos(lat_2) *sin(D_lon/2.0)^2;
      c= 2*atan2(sqrt(a),sqrt(1-a));
      d=R*c;
      end
