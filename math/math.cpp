#include <emscripten/bind.h>
#include <sstream>
#include <map>
#include <iomanip>      // std::setprecision

#ifndef _system_
	#include <system.hpp>
#endif

class WasmSystem : public System 
{

	static std::stringstream out ;

public :

	WasmSystem ( ) : System() {
		
		out = std::stringstream();
		m.verbose = false;
		m.setLog ( [] ( const std::string & log_str) {

			out << "<p>" << log_str << "</p>" << std::endl ;

		});
	
	}
	
	std::string log () {
		return out.str();
	}

};

std::stringstream WasmSystem::out ;

float lerp(float a, float b, float t) {
    return (1 - t) * a + t * b;
}

auto draw() -> int {

  const auto document = emscripten::val::global("document");
  const auto canvas =
      document.call<emscripten::val, std::string>("querySelector", "canvas");

  auto ctx = canvas.call<emscripten::val, std::string>("getContext", "2d");

  const auto width = canvas["width"].as<int>();
  const auto height = canvas["height"].as<int>();

  ctx.call<void>("clearRect", 0, 0, width, height);

  // rect
  ctx.set("fillStyle", "white");
  ctx.call<void>("fillRect", 0, 0, width, height);

  // line
  ctx.set("strokeStyle", "black");
  ctx.call<void>("moveTo", 0, 0);
  ctx.call<void>("lineTo", width, height);
  ctx.call<void>("stroke");

  // text
  ctx.set("fillStyle", "black");
  ctx.set("font", "bold 48px serif");
  ctx.call<void, std::string>("fillText", "Hello World!", width / 2,
                              height / 2);
                              
  const auto newDiv = document.call<emscripten::val, std::string>("createElement", "div");
  auto text = document.call<emscripten::val, std::string>("createTextNode", "ciao mio mio mondo");
  
  newDiv.call<emscripten::val>("appendChild", text);
  const auto body =
      document.call<emscripten::val, std::string>("querySelector", "body");
  body.call<emscripten::val>("appendChild", newDiv);

  return 0;
}

std::string exclaim(std::string message) {
    return message + "!";
}


auto programm( const std::string & str ) -> std::string {

	std::ostringstream oss ;
	WasmSystem system ;
	try 	{

		std::string documento = system.formatProgramm ( str ) ;

		system.init ( documento );
		bool res = system.Execute ();
		if ( res ) {
			
			oss << "<div class=\"var\">" ;
			std::map< std::string, double > var = system.mapVariable ( ) ;
			for ( auto it = var.begin(); it != var.end(); it++ ) {

				std::string var_name = it->first ;
				double var_value = it->second > 1e-5 || it->second < -1e-5 ? it->second : 0;

				oss << "<p>" << var_name << "=" << std::setprecision(3) << var_value << "</p>" << std::endl;

			}

			if ( var.size() == 1 ) {
//				oss << "<a onclick=\"plot()\" class=\"ui-btn\"><img width=\"40\" src=\"/svg/grafico.svg\"/></a>";
				oss << "<div width=\"40\" onclick=\"plot()\" class=\"plot\"></div>";
			}
			oss << "</div>";
		}
		oss << "<div class=\"log\">";
		
		oss << system.log() << std::endl;
		oss << "</div>"  ;

	}
	catch ( const std::string & e ) {
		
		oss << "<div class=\"log\">";
		oss << "E' stato riscontrato un errore fatale durante l'esecuzione :" << "<br>";
		for ( int i=0; i < e.size(); i++ ) {
			if ( e[i] == '\n' ) {
				oss << "<br>";
			}
			else if ( e[i] == '>' ) {
				oss << "&gt;";
			}
			else if ( e[i] == '<' ) {
				oss << "&lt;";
			}
			else {
				oss << e[i];
			}
		}
		oss << "</div>"  ;
	
	}

	return oss.str();

}

auto plot( const std::string & str ) -> std::string {

	WasmSystem system ;
	std::string documento = system.formatProgramm ( str ) ;
	system.init ( documento );
	
	std::string res = system.plot ( 0, 0 );
	
	return res;

}


EMSCRIPTEN_BINDINGS(my_module) {
	emscripten::function("lerp", &lerp);
	emscripten::function("draw", &draw);
	emscripten::function("exclaim", &exclaim);
	emscripten::function("programm", &programm);
	emscripten::function("plot", &plot);
}
