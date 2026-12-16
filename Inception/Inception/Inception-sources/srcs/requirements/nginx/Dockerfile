FROM debian:12
RUN apt-get update && apt-get install -y nginx
COPY conf/site.conf /etc/nginx/sites-available/default
CMD ["nginx", "-g", "daemon off;"]
