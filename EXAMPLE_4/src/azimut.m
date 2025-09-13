function [D,az,baz]=azimut(lon1,lat1,lon2,lat2)
%clear
%lat1=0;
%lon1=0;
%lat2=1;
%lon2=0;
a=sind((lat2-lat1)/2)^2+cosd(lat1)*cosd(lat2)*sind((lon2-lon1)/2)^2;
c=2*atan2(sqrt(a),sqrt(1-a)); %Es en radianes
D=6378.1370*c;

az = atan2(sind(lon2-lon1)*cosd(lat2),cosd(lat1)*sind(lat2)-sind(lat1)*cosd(lat2)*cosd(lon2-lon1) )*180/pi;
baz= atan2(sind(lon1-lon2)*cosd(lat1),cosd(lat2)*sind(lat1)-sind(lat2)*cosd(lat1)*cosd(lon1-lon2) )*180/pi;

end
