"""Generate the UML documentation with Python 3 and Pycairo."""
from pathlib import Path
import math
import cairo
out = Path(__file__).resolve().parent
W,H=1440,960
pdf=cairo.PDFSurface(str(out/'ChronoProjet-UML.pdf'),1080,720)
ink='14283F'; grey='455B72'; blue='225AB5'; green='00755D'; violet='7043AE'; ochre='98490D'
colors={'View':blue,'Model':green,'Controller':violet,'Service':ochre,'Qt':grey,'Application setup':ink}
def color(v):
    c.set_source_rgb(*(int(v[n:n+2],16)/255 for n in (0,2,4)))
def rect(x,y,w,h,k):
    color(k); c.rectangle(x,y,w,h); c.fill()
def text(x,y,s,size=17,k=ink,b=False,center=False,mono=False):
    c.select_font_face('DejaVu Sans Mono' if mono else 'DejaVu Sans',0,int(b))
    c.set_font_size(size);width=c.text_extents(s).x_advance
    color(k);c.move_to(x-width/2 if center else x,y);c.show_text(s)
    return width
def box(x,y,w,name,role,rows,base=''):
    k=colors[role];h=64+24*len(rows)
    rect(x,y,w,h,'FFFFFF');rect(x,y,w,54,k)
    text(x+13,y+17,base or role,13,'FFFFFF',True)
    assert text(x+13,y+42,name,21,'FFFFFF',True)<w-18,name
    for i,r in enumerate(rows):
        if i and r.startswith('+ ') and rows[i-1].startswith('- '):rect(x,y+57+i*24,w,1,'D2DFE9')
        assert text(x+12,y+76+24*i,r,15,ink,mono=True)<w-16,r
    color(k);c.set_line_width(1.4);c.rectangle(x,y,w,h);c.stroke()
def path(points,fill=False):
    c.move_to(*points[0])
    for p in points[1:]:c.line_to(*p)
    if fill:c.close_path();c.fill()
    else:c.stroke()
def link(points,kind='ref'):
    c.set_line_width(2);color(grey)
    if kind=='use':c.set_dash([7,5])
    path(points);c.set_dash([])
    x,y=points[0] if kind=='part' else points[-1]
    a,b=points[1] if kind=='part' else points[-2]
    c.save();c.translate(x,y);c.rotate(math.atan2(b-y,a-x))
    if kind=='part':path([(0,0),(12,-6),(24,0),(12,6)],True)
    elif kind=='base':
        color('FFFFFF');path([(0,0),(16,-8),(16,8)],True);color(grey);path([(0,0),(16,-8),(16,8),(0,0)])
    else:path([(12,-6),(0,0),(12,6)])
    c.restore()
def note(x,y,s):text(x,y,s,15,grey,True)
def page(n,title,sub):
    rect(0,0,W,H,'F2F6FA')
    text(48,38,'CHRONOPROJET — TIME TRACKER     /     UML     •     C++17 & Qt 6',16,blue,True)
    text(1315,38,f'0{n}   /   03',16,grey,True)
    text(46,84,title,36,ink,True)
    text(48,116,sub,19,grey)
    rect(48,864,1344,1,'C8D6E3')
    for x,t,k in [(48,'Composition','part'),(320,'Reference','ref'),(568,'Dependency','use'),(843,'Inheritance','base')]:
        link([(x,898),(x+47,898)],k);text(x+60,904,t,16,ink,True)
    text(1085,904,'+ public      − private',17,ink,True)
    text(48,939,'The diamond marks the owner. Arrows point to the class in use or to the base class. Each diagram shows selected members.',15,grey)
def block(y,title,lines):
    rect(48,y,1344,44+len(lines)*24,'E1EAF4')
    text(66,y+26,title,17,blue,True)
    for i,s in enumerate(lines):text(66,y+52+24*i,s,17)
def overview():
    page(1,'How the three tabs work together','main() passes one StorageManager to Application, which creates the window, stopwatch and three controllers.')
    box(493,150,454,'Application','Application setup',['+ window : MainWindow','+ watch : Stopwatch','+ history, projects, timer'],'Application setup   •   C++ struct')
    box(48,165,310,'MainWindow','View',['+ renderStatus()','+ markSaved()','+ beforeClose'],'View   •   QMainWindow')
    box(1082,165,310,'Stopwatch','Model',['+ start()   + pause()','+ elapsed()   + reset()','+ resumeFrom(ms)'])
    link([(493,215),(358,215)],'part');link([(947,215),(1082,215)],'part')
    for x,sy,k,name,rows in [(48,560,245,'ProjectController',['+ selected()','+ select(name)','+ render()']),(560,720,720,'HistoryController',['+ reload()','+ reset()','- applyFilter()']),(1062,880,1227,'TimerController',['+ recoverSession()','- finish()','- saveProgress()'])]:
        link([(sy,286),(sy,345),(k,345),(k,410)],'part')
        box(x,410,330 if x!=560 else 320,name,'Controller',rows,'Controller   •   QObject')
    link([(378,476),(560,476)]);note(405,464,'resets')
    link([(1062,476),(880,476)]);note(912,464,'reloads')
    link([(1140,546),(1140,594),(204,594),(204,546)]);note(690,585,'reads the selected project')
    for x,name,rows in [(48,'ProjectsView',['+ confirmReset()','+ confirmRemoval()']),(560,'HistoryView',['+ showTotals()','+ chooseCsv()']),(1062,'HomeView',['+ tick(ms)','+ askRecovery()'])]:
        link([(x+48,546),(x+48,650)],'ref' if x==560 else 'use')
        box(x,650,320 if x==560 else 330,name,'View',rows,'View   •   QWidget')
    block(782,'Shared objects',['MainWindow owns all three pages through QStackedWidget. The controllers share the same window and StorageManager.'])
def timer():
    page(2,'From START to a saved session','TimerController connects the buttons to the stopwatch and keeps the project and start time until the session ends.')
    box(48,167,355,'HomeView','View',['+ start, pauseButton, stop','+ render(active, paused)','+ tick(ms)','+ askRecovery(session)'])
    box(525,167,390,'TimerController','Controller',['- watch : Stopwatch&','- current : Session','- autosave : AutoSaveService','- refresh : QTimer','- run()','- saveProgress()','- finish()','+ recoverSession()'])
    box(1037,167,355,'Stopwatch','Model',['- clock : QElapsedTimer','- accumulated : qint64','- suspended : bool','+ start()   + pause()','+ resumeFrom(ms)','+ elapsed()   + reset()'])
    link([(525,240),(403,240)],'use');note(418,228,'50 ms')
    link([(915,240),(1037,240)]);note(932,228,'measures')
    box(48,495,355,'AutoSaveService','Service',['- interval : QTimer','- store : StorageManager&','+ start()   + stop()','+ save(session, paused)'])
    box(525,495,390,'StorageManager','Service',['- names : QStringList','- records : QList<Session>','- pending : optional<Session>','+ load()   + resetAll()','+ checkpoint(session)','+ append(session)','+ interrupted()'])
    box(1037,495,355,'Session','Model',['+ start : QDateTime','+ project : QString','+ milliseconds : qint64'],'Model   •   C++ struct')
    link([(525,374),(228,374),(228,495)],'part');note(242,410,'every 5 seconds')
    link([(403,575),(525,575)]);note(411,561,'saves')
    link([(720,423),(720,495)]);note(737,464,'STOP or window close')
    link([(915,397),(1207,397),(1207,495)],'part');note(1219,449,'1 current')
    link([(915,535),(1037,535)],'part');note(947,524,'0..*')
    link([(915,613),(1037,613)],'part');note(947,602,'0..1')
    block(761,'How data.json records a session',['The pending field holds the latest recovery point. On STOP, append() adds the entry to sessions and clears pending in one write.','PAUSE freezes the timer and saves immediately. RESUME continues from the saved duration, excluding time spent on breaks.'])
def history():
    page(3,'From History to CSV','HistoryModel shows the most recently saved sessions first. HistoryFilter selects sessions by local start date and project.')
    box(48,155,357,'HistoryView','View',['+ table : QTableView*','+ singleDate : QDateEdit*','+ render(rows, total)','+ showTotals(totals, …)'])
    box(515,155,410,'HistoryController','Controller',['- model : HistoryModel','- filter : HistoryFilter','- store : const StorageManager&','+ reload()   + reset()','- applyFilter()'])
    box(1035,155,357,'StorageManager','Service',['+ sessions() : QList<Session>','+ projects() : QStringList','+ addProject(name)','+ removeProject(index)'])
    link([(515,235),(405,235)]);link([(925,235),(1035,235)]);note(936,221,'reads')
    box(48,433,357,'HistoryFilter','Model',['- day : QDate','- project : QString','+ select(date, name)','+ selection() : QList<Session>'])
    box(515,433,410,'HistoryModel','Model',['- records : QList<Session>','+ reload(sessions)','+ data(index, role)','+ totalsFor(sessions) : ProjectTotals'])
    box(1035,433,357,'CsvExporter','Service',['exportCsv(path, sessions)','exportTotalsCsv(path, totals)'],'Service   •   namespace')
    link([(596,339),(596,383),(320,383),(320,433)],'part')
    link([(720,339),(720,433)],'part')
    link([(851,339),(851,383),(1200,383),(1200,433)],'use')
    link([(139,315),(139,433)],'use');note(153,357,'displays')
    link([(405,516),(515,516)]);note(423,505,'source')
    box(48,662,357,'QSortFilterProxyModel','Qt',[])
    box(515,662,410,'QAbstractTableModel','Qt',[])
    link([(218,593),(218,662)],'base');link([(720,593),(720,662)],'base')
    box(1035,610,357,'ProjectTotals','Model',['+ byProject : QMap<QString,qint64>','+ total : qint64'],'Model   •   C++ struct')
    link([(1200,545),(1200,610)],'use');link([(925,563),(980,563),(980,670),(1035,670)],'use')
    block(754,'How the totals match the table',['The table, totals and both CSV exports use the same filtered sessions. The model adds milliseconds before formatting the total.','Each Session stores the project name, so deleting a project leaves its history intact.'])
for n,draw in enumerate([overview,timer,history],1):
    c=cairo.Context(pdf); c.scale(.75,.75);draw();c.show_page()
    surface=cairo.ImageSurface(cairo.FORMAT_RGB24,W,H)
    c=cairo.Context(surface);draw();surface.write_to_png(str(out/f'uml-{n}.png'))
pdf.finish()
